#include <winsock2.h>
#include <ws2tcpip.h>
#include "MiniOSBootDisplay.h"
#include <array>
#include <algorithm>
#include <cstdint>
#include <cstring>
#include <cstdio>
#include <map>
#include <stdexcept>
#include <string>
#include <vector>
#pragma comment(lib, "ws2_32.lib")

namespace PFMiniOS
{
namespace
{
using Bytes = std::vector<unsigned char>;
void Put(Bytes& out, std::uint64_t value, unsigned size) { for (unsigned i = size; i; --i) out.push_back(static_cast<unsigned char>(value >> ((i-1)*8))); }
std::uint64_t Big(const unsigned char* data, unsigned size) { std::uint64_t value=0; for(unsigned i=0;i<size;++i)value=(value<<8)|data[i]; return value; }
std::uint32_t Little(const unsigned char* data, unsigned size) { std::uint32_t value=0; for(unsigned i=0;i<size;++i)value|=std::uint32_t(data[i])<<(8*i); return value; }
class Disk
{
    SOCKET socket = INVALID_SOCKET;
    std::uint64_t serial = 0, bytes = 0;
    Bytes Receive(size_t size)
    {
        Bytes result(size);size_t got=0;
        while(got<size) { const auto count=recv(socket,reinterpret_cast<char*>(result.data()+got),int(size-got),0);
            if(count<=0)throw std::runtime_error("MiniOS disk read timed out");got+=count; }
        return result;
    }
    void Send(const Bytes& data)
    {
        size_t sent=0;while(sent<data.size()) { const auto count=send(socket,reinterpret_cast<const char*>(data.data()+sent),int(data.size()-sent),0);
            if(count<=0)throw std::runtime_error("MiniOS disk write timed out");sent+=count; }
    }
    Bytes Command(unsigned kind, std::uint64_t offset, unsigned size, const Bytes& payload = {})
    {
        if(size>65536 || offset>bytes || size>bytes-offset)throw std::runtime_error("MiniOS disk request outside image");
        Bytes request;Put(request,0x25609513,4);Put(request,0,2);Put(request,kind,2);Put(request,++serial,8);Put(request,offset,8);Put(request,size,4);
        request.insert(request.end(),payload.begin(),payload.end());Send(request);
        const auto reply=Receive(16);
        if(Big(reply.data(),4)!=0x67446698 || Big(reply.data()+4,4) || Big(reply.data()+8,8)!=serial)
            throw std::runtime_error("MiniOS disk operation failed");
        return kind==0 ? Receive(size) : Bytes{};
    }
public:
    explicit Disk(unsigned port)
    {
        socket=::socket(AF_INET,SOCK_STREAM,IPPROTO_TCP);
        if(socket==INVALID_SOCKET)throw std::runtime_error("Cannot create MiniOS disk connection");
        try {
            DWORD timeout=10000;
            BOOL noDelay=TRUE;
            setsockopt(socket,IPPROTO_TCP,TCP_NODELAY,reinterpret_cast<char*>(&noDelay),sizeof(noDelay));
            setsockopt(socket,SOL_SOCKET,SO_RCVTIMEO,reinterpret_cast<char*>(&timeout),sizeof(timeout));
            setsockopt(socket,SOL_SOCKET,SO_SNDTIMEO,reinterpret_cast<char*>(&timeout),sizeof(timeout));
            sockaddr_in address{};address.sin_family=AF_INET;address.sin_addr.s_addr=htonl(INADDR_LOOPBACK);address.sin_port=htons(u_short(port));
            if(connect(socket,reinterpret_cast<sockaddr*>(&address),sizeof(address)))throw std::runtime_error("Cannot connect MiniOS disk");
            const auto hello=Receive(18);
            if(memcmp(hello.data(),"NBDMAGICIHAVEOPT",16) || !(hello[17]&1))throw std::runtime_error("Invalid MiniOS disk greeting");
            Bytes flags;Put(flags,1|(hello[17]&2),4);Send(flags);
            Bytes option;Put(option,0x49484156454f5054ULL,8);Put(option,1,4);Put(option,6,4);
            option.insert(option.end(),{'m','i','n','i','o','s'});Send(option);
            const auto info=Receive(10);bytes=Big(info.data(),8);
            if(Big(info.data()+8,2)&2)throw std::runtime_error("MiniOS boot disk is read-only");
            if(!(hello[17]&2))Receive(124);
        } catch(...) {closesocket(socket);socket=INVALID_SOCKET;throw;}
    }
    ~Disk(){if(socket!=INVALID_SOCKET)closesocket(socket);}
    Bytes Read(std::uint64_t offset,unsigned size){return Command(0,offset,size);}
    void Write(std::uint64_t offset,const Bytes& data){Command(1,offset,unsigned(data.size()),data);}
    void Flush(){Command(3,0,0);}
};
// All edits are staged while the guest is stopped. All validation happens
// before the first write; failed writes are rolled back before guest execution.
class Volume
{
    Disk& disk;
    std::uint64_t base = 0, fat = 0, data = 0;
    unsigned root = 0, clusters = 0;
    unsigned fatSectors=0,fatCopies=0,fsinfo=0,backupBoot=0,reservedSectors=0;
    Bytes allocationFat;
    unsigned allocationCursor=2,allocated=0;
    struct Change { Bytes before, after; };
    std::map<std::uint64_t,Bytes> originalPages;
    std::map<std::uint64_t, Change> changes;
public:
    struct File { unsigned first = 0, size = 0; std::uint64_t entry = 0; unsigned attributes = 0; };
    explicit Volume(Disk& value) : disk(value)
    {
        const auto mbr=disk.Read(0,512);
        if(mbr[510]!=0x55 || mbr[511]!=0xaa)throw std::runtime_error("Unknown MiniOS boot layout");
        base=std::uint64_t(Little(mbr.data()+454,4))*512;
        const auto boot=disk.Read(base,512);
        const unsigned sector=Little(boot.data()+11,2), clusterSectors=boot[13], reserved=Little(boot.data()+14,2);
        reservedSectors=reserved;
        fatSectors=Little(boot.data()+36,4);fatCopies=boot[16];fsinfo=Little(boot.data()+48,2);backupBoot=Little(boot.data()+50,2);
        if(memcmp(boot.data()+82,"FAT32   ",8) || sector!=512 || clusterSectors!=1 || !fatSectors)
            throw std::runtime_error("Unsupported MiniOS boot filesystem; disk preserved");
        fat=base+std::uint64_t(reserved)*512;
        const auto overhead=std::uint64_t(reserved)+std::uint64_t(boot[16])*fatSectors;
        const auto total=Little(boot.data()+32,4);
        if(!boot[16] || overhead>=total)throw std::runtime_error("Invalid MiniOS FAT geometry");
        data=base+overhead*512; clusters=unsigned(total-overhead);
        root=Little(boot.data()+44,4);
    }
    Bytes Block(std::uint64_t offset)
    {
        const auto staged=changes.find(offset);if(staged!=changes.end())return staged->second.after;
        const auto page=offset/65536*65536;auto cached=originalPages.find(page);
        if(cached==originalPages.end())cached=originalPages.emplace(page,disk.Read(page,unsigned(std::min<std::uint64_t>(65536,data+std::uint64_t(clusters)*512-page)))).first;
        const auto within=size_t(offset-page);
        if(within+512>cached->second.size())throw std::runtime_error("MiniOS filesystem block is outside the disk");
        return {cached->second.begin()+within,cached->second.begin()+within+512};
    }
    std::vector<std::uint64_t> Chain(unsigned cluster, unsigned limit)
    {
        std::vector<std::uint64_t> result;
        while(cluster<0xffffff8)
        {
            if(cluster<2 || cluster-2>=clusters || result.size()>=limit)
                throw std::runtime_error("Invalid or oversized MiniOS file chain; disk preserved");
            const auto offset=data+std::uint64_t(cluster-2)*512;
            if(std::find(result.begin(),result.end(),offset)!=result.end())
                throw std::runtime_error("Cyclic MiniOS file chain; disk preserved");
            result.push_back(offset);
            const auto address=fat+(std::uint64_t(cluster)*4/512)*512;
            const auto block=Block(address);
            cluster=Little(block.data()+(cluster*4)%512,4)&0xfffffff;
        }
        return result;
    }
    File Find(unsigned directory, const char* name)
    {
        for(const auto offset:Chain(directory,128))
        {
            const auto block=Block(offset);
            for(unsigned entry=0;entry<512;entry+=32)
            {
                const auto* record=block.data()+entry;
                if(!record[0])return {};
                if(record[0]==0xe5 || (record[11]&8) || memcmp(record,name,11))continue;
                return {(Little(record+20,2)<<16)|Little(record+26,2),Little(record+28,4),offset+entry,record[11]};
            }
        }
        return {};
    }
    File RootFile(const char* name){return Find(root,name);}
    unsigned Directory(unsigned start,const std::vector<std::string>& path,bool create=false)
    {
        for(const auto& part:path)
        {
            auto directory=Find(start,part.c_str());
            if(!directory.entry && create)
            {
                AddMissing(start,part,Bytes(512,0));
                directory=Find(start,part.c_str());
                auto& entry=Stage(directory.entry/512*512);const unsigned at=unsigned(directory.entry%512);
                entry[at+11]=0x10;std::fill(entry.begin()+at+28,entry.begin()+at+32,0);
                auto& block=Stage(data+std::uint64_t(directory.first-2)*512);
                auto dot=[&](unsigned offset,const char* name,unsigned cluster)
                {
                    memcpy(block.data()+offset,name,11);block[offset+11]=0x10;
                    block[offset+20]=static_cast<unsigned char>(cluster>>16);block[offset+21]=static_cast<unsigned char>(cluster>>24);
                    block[offset+26]=static_cast<unsigned char>(cluster);block[offset+27]=static_cast<unsigned char>(cluster>>8);
                };
                dot(0,".          ",directory.first);dot(32,"..         ",start==root?0:start);
                directory.attributes=0x10;
            }
            if(!(directory.attributes&0x10))return 0;
            start=directory.first;
        }
        return start;
    }
    // Exact, idempotent edits from the addon manifest; custom settings stay intact.
    void PatchText(unsigned start,const BootStorage::TextPatch& patch)
    {
        auto path=patch.path;const auto name=path.back();path.pop_back();
        const auto directory=Directory(start,path);if(!directory)return;
        const auto target=Find(directory,name.c_str());
        if(!target.first || !target.size || target.size>60000 || (target.attributes&0x18))return;
        const auto bytes=Read(target);std::string text(bytes.begin(),bytes.end());bool changed=false;
        if(!patch.unlessContains.empty() && text.find(patch.unlessContains)!=std::string::npos)return;
        auto replace=[&](const std::string& from,const std::string& to)
        {
            for(size_t at=0;(at=text.find(from,at))!=std::string::npos;at+=to.size())
            {text.replace(at,from.size(),to);changed=true;}
        };
        // Some upstream settings contain CRCRLF; keep their existing line endings.
        auto doubled=[](const std::string& value)
        {
            std::string result;
            for(size_t i=0;i<value.size();++i){if(value[i]=='\r' && i+1<value.size() && value[i+1]=='\n')result+='\r';result+=value[i];}
            return result;
        };
        const auto doubleFrom=doubled(patch.from);
        if(doubleFrom!=patch.from)replace(doubleFrom,doubled(patch.to));
        replace(patch.from,patch.to);
        auto from=patch.from,to=patch.to;
        from.erase(std::remove(from.begin(),from.end(),'\r'),from.end());
        to.erase(std::remove(to.begin(),to.end(),'\r'),to.end());
        if(from!=patch.from && !from.empty())replace(from,to);
        if(changed)Replace(target,Bytes(text.begin(),text.end()));
    }
    // COP_ENGINE_PATCH: COP-ENG-315 - repair the upstream RAM default before
    // any browser entry point runs, retaining every other setting byte.
    void RepairBrowserDownloads(unsigned directory)
    {
        const auto resources=Find(directory,"RES        ");
        if(!(resources.attributes&0x10))return;
        const auto config=Find(resources.first,"SETTINGS" "CFG");
        if(!config.first || !config.size || config.size>65536 || (config.attributes&0x18))return;
        const auto bytes=Read(config);std::string text(bytes.begin(),bytes.end());
        const std::string old="download_path:/tmp0/1/Downloads",replacement="download_path:/sys/Downloads";
        bool changed=false;
        for(size_t begin=0;begin<text.size();)
        {
            const auto newline=text.find_first_of("\r\n",begin),end=newline==std::string::npos?text.size():newline;
            if(text.compare(begin,end-begin,old)==0)
            {text.replace(begin,end-begin,replacement);changed=true;begin+=replacement.size();}
            else begin=end;
            while(begin<text.size() && (text[begin]=='\r' || text[begin]=='\n'))++begin;
        }
        if(changed)Replace(config,Bytes(text.begin(),text.end()));
    }
    Bytes Read(const File& file)
    {
        if((file.attributes&0x18) || !file.size || file.size>65536)
            throw std::runtime_error("Unsupported MiniOS boot file; disk preserved");
        Bytes result;
        for(const auto offset:Chain(file.first,128))
        { const auto block=Block(offset);result.insert(result.end(),block.begin(),block.end()); }
        if(result.size()<file.size)throw std::runtime_error("Truncated MiniOS boot file; disk preserved");
        result.resize(file.size);return result;
    }
    Bytes& Stage(std::uint64_t offset)
    {
        auto found=changes.find(offset);
        if(found==changes.end())
        {
            const auto page=offset/65536*65536;
            auto cached=originalPages.find(page);
            if(cached==originalPages.end())cached=originalPages.emplace(page,disk.Read(page,unsigned(std::min<std::uint64_t>(65536,data+std::uint64_t(clusters)*512-page)))).first;
            const auto begin=cached->second.begin()+size_t(offset-page);
            Bytes before(begin,begin+512);found=changes.emplace(offset,Change{before,before}).first;
        }
        return found->second.after;
    }
    void Replace(const File& file,const Bytes& bytes)
    {
        auto chain=Chain(file.first,128);
        if(bytes.empty() || bytes.size()>65536)
            throw std::runtime_error("MiniOS replacement is oversized; disk preserved");
        while(bytes.size()>chain.size()*512)
        {
            const auto cluster=Allocate();SetFat(unsigned((chain.back()-data)/512+2),cluster);
            chain.push_back(data+std::uint64_t(cluster-2)*512);
        }
        for(size_t i=0;i<chain.size();++i)
        {
            auto& block=Stage(chain[i]);std::fill(block.begin(),block.end(),0);
            const auto begin=std::min(i*512,bytes.size()),end=std::min((i+1)*512,bytes.size());
            std::copy(bytes.begin()+begin,bytes.begin()+end,block.begin());
        }
        auto& directory=Stage(file.entry/512*512);
        for(unsigned i=0;i<4;++i)directory[file.entry%512+28+i]=static_cast<unsigned char>(bytes.size()>>(8*i));
    }
    void SetFat(unsigned cluster,unsigned next)
    {
        for(unsigned copy=0;copy<fatCopies;++copy)
        {
            auto& block=Stage(fat+std::uint64_t(copy)*fatSectors*512+(std::uint64_t(cluster)*4/512)*512);
            for(unsigned byte=0;byte<4;++byte)block[(cluster*4)%512+byte]=static_cast<unsigned char>(next>>(byte*8));
        }
    }
    unsigned Allocate()
    {
        if(allocationFat.empty())
        {
            const auto size=std::uint64_t(fatSectors)*512;
            if(size>64*1024*1024)throw std::runtime_error("Unsupported MiniOS allocation table");
            for(std::uint64_t offset=0;offset<size;offset+=65536)
            {const auto block=disk.Read(fat+offset,unsigned(std::min<std::uint64_t>(65536,size-offset)));allocationFat.insert(allocationFat.end(),block.begin(),block.end());}
        }
        while(allocationCursor<clusters+2)
        {
            const auto cluster=allocationCursor++;
            if(std::uint64_t(cluster)*4+4>allocationFat.size())break;
            if(Little(allocationFat.data()+cluster*4,4)&0xfffffff)continue;
            std::fill(allocationFat.begin()+cluster*4,allocationFat.begin()+cluster*4+4,0xff);
            SetFat(cluster,0xfffffff);++allocated;return cluster;
        }
        throw std::runtime_error("MiniOS disk is full; factory app repair left the original disk unchanged");
    }
    void AddMissing(unsigned directory,const std::string& name,const Bytes& bytes,size_t limit=65536)
    {
        if(name.size()!=11||bytes.empty()||bytes.size()>limit)throw std::runtime_error("Invalid MiniOS factory asset");
        if(Find(directory,name.c_str()).entry)return;
        auto chain=Chain(directory,128);std::uint64_t slot=0;
        for(const auto offset:chain)
        {
            const auto block=Block(offset);
            for(unsigned entry=0;entry<512;entry+=32)if(!block[entry]||block[entry]==0xe5){slot=offset+entry;break;}
            if(slot)break;
        }
        if(!slot)
        {
            const auto cluster=Allocate();
            const auto last=unsigned((chain.back()-data)/512+2);SetFat(last,cluster);
            slot=data+std::uint64_t(cluster-2)*512;auto& block=Stage(slot);std::fill(block.begin(),block.end(),0);
        }
        unsigned first=0,previous=0;
        for(size_t begin=0;begin<bytes.size();begin+=512)
        {
            const auto cluster=Allocate();if(!first)first=cluster;if(previous)SetFat(previous,cluster);previous=cluster;
            auto& block=Stage(data+std::uint64_t(cluster-2)*512);std::fill(block.begin(),block.end(),0);
            std::copy(bytes.begin()+begin,bytes.begin()+std::min(bytes.size(),begin+512),block.begin());
        }
        auto& block=Stage(slot/512*512);const unsigned at=unsigned(slot%512);const bool end=block[at]==0;
        std::fill(block.begin()+at,block.begin()+at+32,0);std::copy(name.begin(),name.end(),block.begin()+at);block[at+11]=0x20;
        block[at+20]=static_cast<unsigned char>(first>>16);block[at+21]=static_cast<unsigned char>(first>>24);
        block[at+26]=static_cast<unsigned char>(first);block[at+27]=static_cast<unsigned char>(first>>8);
        for(unsigned byte=0;byte<4;++byte)block[at+28+byte]=static_cast<unsigned char>(bytes.size()>>(byte*8));
        if(end)
        {
            if(at+32<512)block[at+32]=0;
            else
            {
                const auto next=std::find(chain.begin(),chain.end(),slot/512*512);
                if(next!=chain.end() && next+1!=chain.end())Stage(*(next+1))[0]=0;
            }
        }
    }
    void Commit()
    {
        unsigned freeClusters=0;
        if(allocated)
            for(unsigned cluster=2;cluster<clusters+2;++cluster)
            {
                if(std::uint64_t(cluster)*4+4>allocationFat.size())throw std::runtime_error("Truncated MiniOS allocation table");
                if(!(Little(allocationFat.data()+cluster*4,4)&0xfffffff))++freeClusters;
            }
        if(allocated && fsinfo && fsinfo<reservedSectors)
            for(unsigned sector:{fsinfo,backupBoot+fsinfo})
            {
                if(sector>=reservedSectors)continue;
                auto& block=Stage(base+std::uint64_t(sector)*512);
                if(Little(block.data(),4)!=0x41615252||Little(block.data()+484,4)!=0x61417272)continue;
                const auto count=freeClusters;
                for(unsigned byte=0;byte<4;++byte){block[488+byte]=static_cast<unsigned char>(count>>(byte*8));block[492+byte]=static_cast<unsigned char>(allocationCursor>>(byte*8));}
            }
        // COP_ENGINE_PATCH: COP-ENG-315 - coalesce bounded NBD requests so a
        // bundled app does not require tens of thousands of sector round trips.
        originalPages.clear();
        std::vector<std::pair<std::uint64_t,Change>> batches;
        for(const auto& item:changes)
        {
            if(item.second.before==item.second.after)continue;
            if(batches.empty() || batches.back().first+batches.back().second.after.size()!=item.first || batches.back().second.after.size()>=65536)
                batches.emplace_back(item.first,Change{});
            auto& batch=batches.back().second;
            batch.before.insert(batch.before.end(),item.second.before.begin(),item.second.before.end());
            batch.after.insert(batch.after.end(),item.second.after.begin(),item.second.after.end());
        }
        changes.clear();
        try
        {
            for(const auto& item:batches)disk.Write(item.first,item.second.after);
            disk.Flush();
            for(const auto& item:batches)if(disk.Read(item.first,unsigned(item.second.after.size()))!=item.second.after)
                throw std::runtime_error("MiniOS boot-volume verification failed");
        }
        catch(...)
        {
            try {for(const auto& item:batches)disk.Write(item.first,item.second.before);disk.Flush();}catch(...){}
            throw;
        }
    }
};
}
void ConfigureBootDisplay(unsigned port, unsigned width, unsigned height,const BootStorage& storage)
{
    Disk disk(port);Volume volume(disk);
    const auto config=volume.RootFile("CONFIG  INI");
    if(!config.first || config.size>512)throw std::runtime_error("KolibriOS CONFIG.INI not found; disk preserved");
    auto content=volume.Read(config);
    const std::string body(content.begin(),content.end());
    unsigned resolution=0,system=0;
    for(size_t begin=0;begin<body.size();)
    {
        const auto newline=body.find_first_of("\r\n",begin),end=newline==std::string::npos?body.size():newline;
        const auto line=body.substr(begin,end-begin);
        const size_t comment=!line.empty() && line[0]==';'?1:0;
        std::string value;
        if(line.compare(comment,11,"resolution=")==0)
        {value="resolution="+std::to_string(width)+"*"+std::to_string(height);++resolution;}
        else if(storage.systemOnHdd && line.compare(comment,8,"syspath=")==0)
        {value="syspath=/HD0/1/KOLIBRIOS";++system;}
        if(!value.empty())
        {
            if(value.size()>line.size())throw std::runtime_error("KolibriOS boot field is too short; disk preserved");
            std::fill(content.begin()+begin,content.begin()+end,' ');
            std::copy(value.begin(),value.end(),content.begin()+begin);
        }
        begin=end==body.size()?end:end+1;
    }
    if(resolution!=1 || (storage.systemOnHdd && system!=1))throw std::runtime_error("Ambiguous KolibriOS boot config; disk preserved");
    volume.Replace(config,content);
    if(storage.systemOnHdd)
    {
        const auto systemDir=volume.RootFile("KOLIBR~1   ");
        if(!(systemDir.attributes&0x10))throw std::runtime_error("KolibriOS HDD system directory is missing; disk preserved");
        const auto settings=volume.Find(systemDir.first,"SETTINGS   ");
        for(const auto& file:storage.factoryFiles)
        {
            const auto directory=volume.Directory(systemDir.first,file.directory,file.createDirectories);
            if(!directory)
            {
                if(file.createDirectories)throw std::runtime_error("MiniOS factory directory is unavailable; disk preserved");
                continue; // An existing application's folder may have been deliberately deleted.
            }
            const auto target=volume.Find(directory,file.name.c_str());
            if(!target.entry && file.addMissing)volume.AddMissing(directory,file.name,file.bytes,16*1024*1024);
            else if(target.first && target.size<=65536 && !(target.attributes&0x18))
                for(const auto& previous:file.previousVersions)
                    if(target.size==previous.size() && volume.Read(target)==previous){volume.Replace(target,file.bytes);break;}
        }
        if(!storage.firstRunSettings.empty())
        {
            if(!storage.firstRunSkin.empty())volume.Replace(volume.Find(systemDir.first,"DEFAULT SKN"),storage.firstRunSkin);
            if(!(settings.attributes&0x10))throw std::runtime_error("KolibriOS first-run settings folder is missing");
            for(const auto& file:storage.firstRunSettings)
            {
                if(file.name.size()!=11)throw std::runtime_error("Invalid MiniOS first-run setting");
                const auto target=volume.Find(settings.first,file.name.c_str());
                if(!target.first)throw std::runtime_error("KolibriOS first-run setting file is missing");
                volume.Replace(target,file.bytes);
            }
        }
        if((storage.desktopLinks || !storage.desktopShortcuts.empty()) && (settings.attributes&0x10))
        {
            const auto icons=volume.Find(settings.first,"ICON    INI");
            if(icons.first && icons.size && icons.size<60000)
            {
                const auto bytes=volume.Read(icons);std::string text(bytes.begin(),bytes.end());unsigned next=0;
                for(unsigned i=0;i<256;++i){char section[8];sprintf_s(section,"[%02X]",i);if(text.find(section)!=std::string::npos)next=i+1;}
                auto add=[&](const char* name,const char* path,const char* param,unsigned icon,unsigned x,unsigned y)
                {
                    if(next>=256)throw std::runtime_error("MiniOS desktop has no free shortcut slots");
                    text+="\r\n";char section[8];sprintf_s(section,"[%02X]",next++);text+=section;
                    text+="\r\nname="+std::string(name)+"\r\npath="+path+"\r\nparam="+param+"\r\nico="+std::to_string(icon)+"\r\nx="+std::to_string(x)+"\r\ny="+std::to_string(y)+"\r\n";
                };
                if(storage.desktopLinks)
                {
                    if(text.find("param=http://10.0.2.2:17695/")==std::string::npos)add("Files","/sys/NETWORK/NETSURF","http://10.0.2.2:17695/",125,272,0);
                    if(text.find("name=Language")==std::string::npos)add("Language","/sys/SETUP","",5,272,68);
                }
                for(const auto& link:storage.desktopShortcuts)
                    if(text.find("name="+link.name+"\r")==std::string::npos && text.find("name="+link.name+"\n")==std::string::npos)
                        add(link.name.c_str(),link.path.c_str(),link.param.c_str(),link.icon,link.x,link.y);
                volume.Replace(icons,Bytes(text.begin(),text.end()));
            }
        }
        const auto welcome=volume.Find(systemDir.first,"WELCOME HTM");
        if(welcome.first && welcome.size==storage.originalWelcome.size() && !storage.originalWelcome.empty() && volume.Read(welcome)==storage.originalWelcome)
            volume.Replace(welcome,storage.persistentWelcome);
        const auto network=volume.Find(systemDir.first,"NETWORK    ");
        const auto games=volume.Find(systemDir.first,"GAMES      ");
        if(!storage.games.empty() && !(games.attributes&0x10))throw std::runtime_error("MiniOS games folder is missing");
        for(const auto& file:storage.games)volume.AddMissing(games.first,file.name,file.bytes);
        if(!storage.browserArchive.empty())volume.AddMissing(systemDir.first,"NETSURF ZIP",storage.browserArchive,16*1024*1024);
        const auto downloads=volume.Find(systemDir.first,"DOWNLO~1   ");
        if(downloads.attributes&0x10)
        {
            const auto installed=volume.Find(downloads.first,"NETSURF    ");
            if(installed.attributes&0x10)volume.RepairBrowserDownloads(installed.first);
        }
        const auto legacyBrowser=volume.Find(systemDir.first,"NETSURF    ");
        if(legacyBrowser.attributes&0x10)volume.RepairBrowserDownloads(legacyBrowser.first);
        if(network.attributes&0x10)
        {
            const auto downloader=volume.Find(network.first,"DL         ");
            // Respect user modifications and deleted applications. Only replace
            // the exact pinned factory program, never restore it at every boot.
            if(downloader.first && downloader.size==storage.originalDownloader.size() && !storage.originalDownloader.empty() &&
                volume.Read(downloader)==storage.originalDownloader)
                volume.Replace(downloader,storage.persistentDownloader);
            const auto browser=volume.Find(network.first,"NETSURF    ");
            if(browser.first && !storage.persistentNetsurf.empty())
            {
                const bool factory=browser.size==storage.originalNetsurf.size() && !storage.originalNetsurf.empty();
                const bool previous=browser.size==storage.previousNetsurf.size() && !storage.previousNetsurf.empty();
                const bool legacy=std::any_of(storage.legacyNetsurfLaunchers.begin(),storage.legacyNetsurfLaunchers.end(),[&](const Bytes& bytes){return bytes.size()==browser.size;});
                if(factory || previous || legacy)
                {
                    const auto content=volume.Read(browser);
                    if((factory && content==storage.originalNetsurf) || (previous && content==storage.previousNetsurf) ||
                        std::any_of(storage.legacyNetsurfLaunchers.begin(),storage.legacyNetsurfLaunchers.end(),[&](const Bytes& bytes){return content==bytes;}))
                        volume.Replace(browser,storage.persistentNetsurf);
                }
            }
        }
    }
    if(storage.systemOnHdd)
    {
        const auto systemDir=volume.RootFile("KOLIBR~1   ");
        for(const auto& patch:storage.textPatches)volume.PatchText(systemDir.first,patch);
    }
    volume.Commit();
}
}
