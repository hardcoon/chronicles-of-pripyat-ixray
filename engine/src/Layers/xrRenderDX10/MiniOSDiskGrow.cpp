// COP_ENGINE_PATCH: COP-ENG-315 - preserve cluster numbers while growing FAT32.
#include "MiniOSDiskGrow.h"
#include <windows.h>
#include <winioctl.h>
#include <algorithm>
#include <cstring>
#include <fstream>
#include <stdexcept>
#include <vector>

namespace PFMiniOS
{
namespace
{
using Bytes=std::vector<unsigned char>;
unsigned Little(const Bytes& data,size_t at,unsigned length)
{
    unsigned result=0;
    for(unsigned i=0;i<length;++i)result|=unsigned(data.at(at+i))<<(8*i);
    return result;
}
std::uint64_t Long(const Bytes& data,size_t at)
{
    return Little(data,at,4)|(std::uint64_t(Little(data,at+4,4))<<32);
}
void Put(Bytes& data,size_t at,std::uint64_t value,unsigned length)
{
    for(unsigned i=0;i<length;++i)data.at(at+i)=static_cast<unsigned char>(value>>(8*i));
}
unsigned Crc(const Bytes& data,size_t length=0)
{
    unsigned value=0xffffffff;
    for(size_t i=0;i<(length?length:data.size());++i)
    {
        value^=data[i];for(unsigned bit=0;bit<8;++bit)value=(value>>1)^(0xedb88320u&(0u-(value&1)));
    }
    return value^0xffffffff;
}
bool GptHeader(const Bytes& header)
{
    if(std::memcmp(header.data(),"EFI PART",8))return false;
    const auto length=Little(header,12,4),expected=Little(header,16,4);
    if(length<92 || length>512)return false;
    auto copy=header;Put(copy,16,0,4);return Crc(copy,length)==expected;
}
void GptChecksum(Bytes& header)
{
    Put(header,16,0,4);Put(header,16,Crc(header,Little(header,12,4)),4);
}
Bytes Read(std::fstream& file,std::uint64_t at,size_t length)
{
    Bytes data(length);file.clear();file.seekg(at);file.read(reinterpret_cast<char*>(data.data()),length);
    if(!file)throw std::runtime_error("MiniOS disk expansion read failed");
    return data;
}
void Write(std::fstream& file,std::uint64_t at,const Bytes& data)
{
    file.clear();file.seekp(at);file.write(reinterpret_cast<const char*>(data.data()),data.size());
    if(!file)throw std::runtime_error("MiniOS disk expansion write failed");
}
void Resize(const std::filesystem::path& path,std::uint64_t bytes)
{
    HANDLE file=CreateFileW(path.c_str(),GENERIC_READ|GENERIC_WRITE,0,nullptr,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,nullptr);
    if(file==INVALID_HANDLE_VALUE)throw std::runtime_error("Cannot open private MiniOS expansion image");
    DWORD returned=0;
    // Best effort: non-sparse host filesystems can still grow normally.
    DeviceIoControl(file,FSCTL_SET_SPARSE,nullptr,0,nullptr,0,&returned,nullptr);
    LARGE_INTEGER size{};size.QuadPart=bytes;
    const bool ok=SetFilePointerEx(file,size,nullptr,FILE_BEGIN) && SetEndOfFile(file) && FlushFileBuffers(file);
    CloseHandle(file);
    if(!ok)throw std::runtime_error("Cannot extend private MiniOS expansion image");
}
}
void GrowFat32Image(const std::filesystem::path& path,std::uint64_t bytes)
{
    const auto oldBytes=std::filesystem::file_size(path);
    if(bytes<=oldBytes)return;
    if(bytes%512 || bytes>4ULL*1024*1024*1024)throw std::runtime_error("Invalid MiniOS disk capacity");
    std::fstream file(path,std::ios::in|std::ios::out|std::ios::binary);
    if(!file)throw std::runtime_error("Cannot open private MiniOS expansion image");
    auto mbr=Read(file,0,512);
    if(mbr[510]!=0x55 || mbr[511]!=0xaa || (mbr[450]!=0x0b && mbr[450]!=0x0c && mbr[450]!=0xef))
        throw std::runtime_error("Unknown MiniOS partition layout; disk preserved");
    const std::uint64_t start=Little(mbr,454,4),base=start*512;
    bool gpt=false;
    for(unsigned part=1;part<4;++part)
    {
        const auto at=446+part*16;
        if(!mbr[at+4] && !Little(mbr,at+12,4))continue;
        // The pinned image uses a hybrid MBR: the second protective entry
        // covers only the GPT header/table before the one FAT partition.
        if(part==1 && mbr[at+4]==0xee && Little(mbr,at+8,4)==1 && Little(mbr,at+12,4)==start-1)gpt=true;
        else throw std::runtime_error("Multiple MiniOS data partitions; automatic expansion cancelled");
    }
    if(start<1 || base+512>oldBytes)throw std::runtime_error("Invalid MiniOS partition start");
    auto boot=Read(file,base,512);
    const auto reserved=Little(boot,14,2),oldFat=Little(boot,36,4),oldTotal=Little(boot,32,4);
    const unsigned copies=boot[16],clusterSectors=boot[13];
    if(boot[510]!=0x55 || boot[511]!=0xaa || std::memcmp(boot.data()+82,"FAT32   ",8) ||
        Little(boot,11,2)!=512 || clusterSectors!=1 || !reserved || !oldFat || copies!=2 ||
        oldTotal!=Little(mbr,458,4) || base+std::uint64_t(oldTotal)*512>oldBytes)
        throw std::runtime_error("Unsupported MiniOS FAT geometry; disk preserved");
    const std::uint64_t oldOverhead=reserved+std::uint64_t(copies)*oldFat;
    if(oldTotal<=oldOverhead || oldFat*512ULL>64*1024*1024)
        throw std::runtime_error("Invalid MiniOS FAT capacity");
    const std::uint64_t oldClusters=oldTotal-oldOverhead,tail=oldBytes/512-start-oldTotal;
    const std::uint64_t newTotal=bytes/512-start-tail;
    const std::uint64_t newFat=(newTotal-reserved+2+129)/130;
    const std::uint64_t newOverhead=reserved+copies*newFat,newClusters=newTotal-newOverhead;
    if(newFat<=oldFat || newClusters<=oldClusters || oldClusters+2>oldFat*128ULL ||
        newClusters+2>newFat*128 || newClusters>=0x0ffffff5 || Little(boot,44,4)<2 || Little(boot,44,4)>=oldClusters+2)
        throw std::runtime_error("Invalid MiniOS expansion geometry");
    const auto infoSector=Little(boot,48,2),backupSector=Little(boot,50,2);
    if(!infoSector || infoSector>=reserved || !backupSector || backupSector+infoSector>=reserved)
        throw std::runtime_error("Unsupported MiniOS boot backup layout");
    auto info=Read(file,base+infoSector*512ULL,512);
    if(Little(info,0,4)!=0x41615252 || Little(info,484,4)!=0x61417272 || Little(info,508,4)!=0xaa550000)
        throw std::runtime_error("Invalid MiniOS FAT info sector");
    const auto oldTable=Read(file,base+reserved*512ULL,size_t(oldFat)*512);
    if(oldTable!=Read(file,base+(reserved+oldFat)*512ULL,size_t(oldFat)*512))
        throw std::runtime_error("MiniOS FAT copies differ; expansion cancelled");
    std::uint64_t used=0;
    for(std::uint64_t c=2;c<oldClusters+2;++c)if(Little(oldTable,size_t(c)*4,4)&0x0fffffff)++used;
    Bytes table(size_t(newFat)*512,0);
    std::copy_n(oldTable.begin(),size_t(oldClusters+2)*4,table.begin());
    Bytes primary,secondary,entries;
    std::uint64_t backupLba=0,backupEntries=0,entryLba=0;
    if(gpt)
    {
        primary=Read(file,512,512);
        const auto count=Little(primary,80,4),entrySize=Little(primary,84,4);
        if(!GptHeader(primary) || Long(primary,24)!=1 || Long(primary,32)!=oldBytes/512-1 ||
            !count || count>1024 || entrySize<128 || entrySize>1024)
            throw std::runtime_error("Unsupported MiniOS GPT header");
        entryLba=Long(primary,72);
        const std::uint64_t entryBytes=std::uint64_t(count)*entrySize,entrySectors=(entryBytes+511)/512;
        if(entryLba<2 || entryLba+entrySectors>start || tail<entrySectors+1)
            throw std::runtime_error("Invalid MiniOS GPT table bounds");
        entries=Read(file,entryLba*512,size_t(entryBytes));
        if(Crc(entries)!=Little(primary,88,4) || Long(entries,32)!=start || Long(entries,40)!=start+oldTotal-1)
            throw std::runtime_error("MiniOS GPT and MBR geometry differ");
        for(unsigned i=1;i<count;++i)
            for(unsigned byte=0;byte<16;++byte)if(entries[size_t(i)*entrySize+byte])
                throw std::runtime_error("Multiple MiniOS GPT data partitions; expansion cancelled");
        secondary=Read(file,(oldBytes/512-1)*512,512);
        if(!GptHeader(secondary) || Long(secondary,24)!=oldBytes/512-1 || Long(secondary,32)!=1 ||
            Long(secondary,72)!=oldBytes/512-1-entrySectors ||
            entries!=Read(file,Long(secondary,72)*512,size_t(entryBytes)))
            throw std::runtime_error("Invalid MiniOS backup GPT");
        backupLba=bytes/512-1;backupEntries=backupLba-entrySectors;
        Put(entries,40,start+newTotal-1,8);
        Put(primary,32,backupLba,8);Put(primary,48,backupEntries-1,8);Put(primary,88,Crc(entries),4);GptChecksum(primary);
        secondary=primary;Put(secondary,24,backupLba,8);Put(secondary,32,1,8);Put(secondary,72,backupEntries,8);GptChecksum(secondary);
    }
    file.close();Resize(path,bytes);file.open(path,std::ios::in|std::ios::out|std::ios::binary);
    if(!file)throw std::runtime_error("Cannot reopen private MiniOS expansion image");
    const auto oldData=base+oldOverhead*512,newData=base+newOverhead*512;
    // Copy backwards: destination overlaps the old data region. No cluster
    // numbers, directory entries, file contents or volume identity change.
    for(std::uint64_t left=oldClusters*512;left;)
    {
        const auto count=size_t((std::min)(left,1024ULL*1024));left-=count;
        const auto data=Read(file,oldData+left,count);
        Write(file,newData+left,data);file.flush();
        if(data!=Read(file,newData+left,count))throw std::runtime_error("MiniOS expansion readback mismatch");
    }
    Write(file,base+reserved*512ULL,table);Write(file,base+(reserved+newFat)*512ULL,table);
    Put(boot,32,newTotal,4);Put(boot,36,newFat,4);Put(mbr,458,newTotal,4);
    Put(info,488,newClusters-used,4);Put(info,492,oldClusters+2,4);
    if(gpt)
    {
        Write(file,entryLba*512,entries);Write(file,backupEntries*512,entries);
        Write(file,backupLba*512,secondary);Write(file,512,primary);
    }
    Write(file,base+infoSector*512ULL,info);Write(file,base+backupSector*512ULL,boot);
    Write(file,base+(backupSector+infoSector)*512ULL,info);Write(file,0,mbr);Write(file,base,boot);
    file.flush();if(!file)throw std::runtime_error("MiniOS expansion flush failed");
    if(Read(file,base+reserved*512ULL,table.size())!=table || Read(file,base,512)!=boot)
        throw std::runtime_error("MiniOS expansion metadata readback mismatch");
}
}
