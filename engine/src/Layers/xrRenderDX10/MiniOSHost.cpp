#ifndef PF_MINIOS_STANDALONE
#include "stdafx.h"
#endif
// COP_ENGINE_PATCH: COP-ENG-315
#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#include <bcrypt.h>
#include "MiniOSHost.h"
#include "MiniOSSettings.h"
#include "MiniOSBootDisplay.h"
#include "MiniOSDiskGrow.h"
#include <json/json.hpp>
#include <algorithm>
#include <chrono>
#include <condition_variable>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <mutex>
#include <sstream>
#include <stdexcept>
#include <thread>
#include <vector>
#pragma comment(lib, "ws2_32.lib")
#pragma comment(lib, "bcrypt.lib")

namespace PFMiniOS
{
namespace
{
using Json = nlohmann::json;
namespace fs = std::filesystem;
using Clock = std::chrono::steady_clock;
struct Handle
{
    HANDLE value = INVALID_HANDLE_VALUE;
    Handle() = default;
    explicit Handle(HANDLE value) : value(value) {}
    ~Handle() { reset(); }
    Handle(const Handle&) = delete;
    Handle& operator=(const Handle&) = delete;
    void reset(HANDLE next = INVALID_HANDLE_VALUE)
    {
        if (value != INVALID_HANDLE_VALUE && value != nullptr) CloseHandle(value);
        value = next;
    }
    bool valid() const { return value != INVALID_HANDLE_VALUE && value != nullptr; }
};
std::string UnexpectedExit(HANDLE process)
{
    DWORD code=0;GetExitCodeProcess(process,&code);
    std::ostringstream text;text<<"QEMU exited unexpectedly (0x"<<std::hex<<code<<"); session remains marked dirty";
    return text.str();
}
std::wstring Wide(const std::string& text)
{
    if (text.empty()) return {};
    int size = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, text.data(), int(text.size()), nullptr, 0);
    if (!size) throw std::runtime_error("Invalid UTF-8 path");
    std::wstring result(size, 0);
    MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, text.data(), int(text.size()), result.data(), size);
    return result;
}
std::string Narrow(const fs::path& path)
{
    const auto text = path.u8string();
    return std::string(text.begin(), text.end());
}
std::wstring Quote(const std::wstring& text)
{
    std::wstring result = L"\"";
    unsigned slashes = 0;
    for (wchar_t ch : text)
    {
        if (ch == L'\\') { ++slashes; continue; }
        result.append(ch == L'"' ? slashes * 2 + 1 : slashes, L'\\');
        result += ch; slashes = 0;
    }
    result.append(slashes * 2, L'\\');
    return result + L'"';
}
std::string Sha256(const fs::path& path)
{
    std::ifstream input(path, std::ios::binary);
    if (!input) throw std::runtime_error("Cannot read MiniOS runtime");
    BCRYPT_ALG_HANDLE algorithm = nullptr;
    BCRYPT_HASH_HANDLE hash = nullptr;
    if (BCryptOpenAlgorithmProvider(&algorithm, BCRYPT_SHA256_ALGORITHM, nullptr, 0) < 0)
        throw std::runtime_error("SHA256 provider failed");
    DWORD objectSize = 0, bytes = 0;
    BCryptGetProperty(algorithm, BCRYPT_OBJECT_LENGTH, reinterpret_cast<PUCHAR>(&objectSize), sizeof(objectSize), &bytes, 0);
    std::vector<unsigned char> object(objectSize), buffer(1024 * 1024);
    std::vector<unsigned char> digest(32);
    bool ok = BCryptCreateHash(algorithm, &hash, object.data(), objectSize, nullptr, 0, 0) >= 0;
    while (ok && input)
    {
        input.read(reinterpret_cast<char*>(buffer.data()), buffer.size());
        if (input.gcount()) ok = BCryptHashData(hash, buffer.data(), ULONG(input.gcount()), 0) >= 0;
    }
    ok = ok && input.eof() && BCryptFinishHash(hash, digest.data(), ULONG(digest.size()), 0) >= 0;
    if (hash) BCryptDestroyHash(hash);
    BCryptCloseAlgorithmProvider(algorithm, 0);
    if (!ok) throw std::runtime_error("MiniOS runtime hash failed");
    std::ostringstream result;
    for (unsigned char ch : digest) result << std::hex << std::setw(2) << std::setfill('0') << unsigned(ch);
    return result.str();
}
Json ReadJson(const fs::path& path)
{
    std::ifstream stream(path, std::ios::binary);
    if (!stream) throw std::runtime_error("Missing MiniOS manifest");
    return Json::parse(stream);
}
std::vector<unsigned char> CheckedAsset(const fs::path& path,const std::string& hash,std::uintmax_t limit=65536)
{
    if(!fs::exists(path) || fs::file_size(path)>limit || Sha256(path)!=hash)
        throw std::runtime_error("MiniOS persistent-storage asset does not match the manifest");
    std::ifstream file(path,std::ios::binary);
    return {std::istreambuf_iterator<char>(file),std::istreambuf_iterator<char>()};
}
// COP_ENGINE_PATCH: COP-ENG-315 - bounded standard USTAR factory bundles.
// Names are relative FAT 8.3 paths; no links, host paths or overwrite operations.
std::vector<BootStorage::ExtraFile> FactoryBundle(const fs::path& path,const std::string& hash,const std::vector<std::string>& prefix)
{
    const auto tar=CheckedAsset(path,hash,64*1024*1024);
    auto invalid=[]{throw std::runtime_error("Invalid MiniOS factory bundle; disk preserved");};
    auto octal=[&](size_t at,size_t count)
    {
        std::uint64_t value=0;bool ended=false;
        for(size_t i=0;i<count;++i)
        {
            const auto c=tar[at+i];
            if(c==0 || c==' '){ended=true;continue;}
            if(ended || c<'0' || c>'7')invalid();
            value=value*8+(c-'0');if(value>64*1024*1024)invalid();
        }
        return size_t(value);
    };
    std::vector<BootStorage::ExtraFile> files;std::vector<std::string> names;
    for(size_t at=0;at+512<=tar.size();)
    {
        if(!tar[at])
        {
            if(std::any_of(tar.begin()+at,tar.end(),[](unsigned char c){return c!=0;}))invalid();
            return files;
        }
        unsigned checksum=0;for(size_t i=0;i<512;++i)checksum+=i>=148 && i<156?' ':tar[at+i];
        if(checksum!=octal(at+148,8) || memcmp(tar.data()+at+257,"ustar",5) || tar[at+345] ||
            (tar[at+156]!=0 && tar[at+156]!='0'))invalid();
        const auto size=octal(at+124,12);if(!size || size>16*1024*1024 || size>tar.size()-at-512 || files.size()>=1024)invalid();
        std::string name;
        for(size_t i=0;i<100 && tar[at+i];++i)name+=char(tar[at+i]);
        for(auto& c:name)if(c>='a' && c<='z')c-=32;
        if(name.empty() || name.front()=='/' || std::find(names.begin(),names.end(),name)!=names.end())invalid();
        names.push_back(name);auto parts=prefix;
        for(size_t begin=0;begin<name.size();)
        {
            const auto slash=name.find('/',begin);auto part=name.substr(begin,slash==std::string::npos?name.size()-begin:slash-begin);
            for(auto& c:part)if(c>='a' && c<='z')c-=32;
            const auto dot=part.find('.');const auto stem=part.substr(0,dot),ext=dot==std::string::npos?std::string{}:part.substr(dot+1);
            if(stem.empty() || stem.size()>8 || (dot!=std::string::npos && ext.empty()) || ext.size()>3 || stem.find_first_not_of("ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-~")!=std::string::npos || ext.find_first_not_of("ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-")!=std::string::npos)invalid();
            parts.push_back(stem+std::string(8-stem.size(),' ')+ext+std::string(3-ext.size(),' '));
            if(parts.size()>8)invalid();
            if(slash==std::string::npos)break;
            if(!ext.empty() || slash+1==name.size())invalid();begin=slash+1;
        }
        const auto shortName=parts.back();parts.pop_back();
        BootStorage::ExtraFile file{shortName,{tar.begin()+at+512,tar.begin()+at+512+size},parts};file.createDirectories=true;
        files.push_back(std::move(file));at+=512+((size+511)/512)*512;
    }
    invalid();return {};
}
bool Decimal(const std::wstring& value)
{
    return !value.empty() && std::all_of(value.begin(),value.end(),[](wchar_t c){return c>=L'0' && c<=L'9';});
}
bool GeneratedHistory(std::wstring name)
{
    if(name.size()>8 && name.substr(name.size()-8)==L".pending")name.resize(name.size()-8);
    const auto extension=fs::path(name).extension().wstring();
    const auto stem=fs::path(name).stem().wstring();
    if(stem.rfind(L"grow-",0)==0 && Decimal(stem.substr(5)))return extension==L".raw" || extension==L".qcow2";
    std::wstring stage;
    if(stem.rfind(L"system.pre-",0)==0 && extension==L".qcow2")stage=stem.substr(11);
    else if(stem.rfind(L"session.pre-",0)==0 && extension==L".json")stage=stem.substr(12);
    else return false;
    for(const auto* fixed:{L"appfix-v1",L"browser-v1",L"desktop-v1",L"downloads-v2",L"grow-v1",L"hdd-v1"})
        if(stage==fixed)return true;
    for(const std::wstring prefix:{L"factory-files-v",L"shortcuts-v",L"text-patches-v"})
        if(stage.rfind(prefix,0)==0 && Decimal(stage.substr(prefix.size())))return true;
    return false;
}
bool PlainPath(const fs::path& path,bool directory)
{
    const auto attributes=GetFileAttributesW(path.c_str());
    return attributes!=INVALID_FILE_ATTRIBUTES && !(attributes&FILE_ATTRIBUTE_REPARSE_POINT) &&
        bool(attributes&FILE_ATTRIBUTE_DIRECTORY)==directory;
}
// COP_ENGINE_PATCH: COP-ENG-315 - retire only our old generated history.
// Never recurse through links, unknown files, or another user's directory.
bool ResetHistoryFiles(const fs::path& path,std::vector<fs::path>& files,bool nested=false)
{
    if(!PlainPath(path,true))return false;
    for(const auto& item:fs::directory_iterator(path))
    {
        const auto name=item.path().filename().wstring();
        if(!nested && name==L"failed-new" && PlainPath(item.path(),true))
        {if(!ResetHistoryFiles(item.path(),files,true))return false;}
        else if((name==L"system.qcow2" || name==L"session.json") && PlainPath(item.path(),false))files.push_back(item.path());
        else return false;
    }
    return true;
}
void PruneStorageHistory(const fs::path& user) noexcept
{
    try
    {
        if(!PlainPath(user,true))return;
        for(const auto& item:fs::directory_iterator(user))
            if(GeneratedHistory(item.path().filename().wstring()) && PlainPath(item.path(),false))
            {std::error_code error;fs::remove(item.path(),error);}
        const auto profiles=user/L"profiles";
        if(!PlainPath(profiles,true))return;
        for(const auto& item:fs::directory_iterator(profiles))
        {
            const auto name=item.path().filename().wstring();
            if(name.rfind(L"reset-",0)!=0 || !Decimal(name.substr(6)))continue;
            std::vector<fs::path> files;
            if(!ResetHistoryFiles(item.path(),files))continue;
            std::error_code error;
            for(const auto& file:files)fs::remove(file,error);
            if(PlainPath(item.path()/L"failed-new",true))fs::remove(item.path()/L"failed-new",error);
            fs::remove(item.path(),error);
        }
        std::error_code error;fs::remove(profiles,error); // only if empty
    }
    catch(...){} // Retry optional housekeeping after the next successful start.
}
std::uint64_t ImageCapacity(const fs::path& path)
{
    std::ifstream file(path,std::ios::binary);unsigned char header[32]{};
    file.read(reinterpret_cast<char*>(header),sizeof(header));
    if(!file || memcmp(header,"QFI\xfb",4))throw std::runtime_error("Unsupported MiniOS disk image");
    std::uint64_t size=0;for(unsigned i=24;i<32;++i)size=(size<<8)|header[i];
    return size;
}
void WriteJson(const fs::path& path, const Json& value)
{
    const auto temp = fs::path(path.wstring() + L".pending");
    const auto data = value.dump(2) + "\n";
    Handle file(CreateFileW(temp.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr));
    if (!file.valid()) throw std::runtime_error("Cannot write MiniOS session metadata");
    DWORD written = 0;
    if (!WriteFile(file.value, data.data(), DWORD(data.size()), &written, nullptr) ||
        written != data.size() || !FlushFileBuffers(file.value))
        throw std::runtime_error("Cannot flush MiniOS session metadata");
    file.reset();
    if (!MoveFileExW(temp.c_str(), path.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH))
        throw std::runtime_error("Cannot commit MiniOS session metadata");
}
// COP_ENGINE_PATCH: COP-ENG-324 - let Winsock skip excluded TCP ranges.
unsigned LoopbackPort(unsigned requested = 0)
{
    SOCKET sock = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (sock == INVALID_SOCKET) throw std::runtime_error("Socket creation failed");
    sockaddr_in address{}; address.sin_family = AF_INET;
    address.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    address.sin_port = htons(static_cast<u_short>(requested));
    if (bind(sock, reinterpret_cast<sockaddr*>(&address), sizeof(address)) != 0)
    {
        closesocket(sock);
        if (requested) return 0;
        throw std::runtime_error("Local socket bind failed");
    }
    int size = sizeof(address);
    if (getsockname(sock, reinterpret_cast<sockaddr*>(&address), &size) != 0)
    { closesocket(sock); throw std::runtime_error("Cannot query local socket port"); }
    const unsigned port = ntohs(address.sin_port);
    closesocket(sock);
    return port;
}
unsigned FreePort(unsigned sharedPort, unsigned first = 1, unsigned reserved = 0)
{
    const unsigned port = LoopbackPort();
    if (port >= first && port != reserved && port != sharedPort) return port;

    // A custom dynamic range can return a long sequence of ports below 5900.
    // Probe one port per 256-port block in the private range to skip exclusions.
    for (unsigned block = 49152; block < 65536; block += 256)
    {
        const unsigned candidate = block + port % 256;
        if (candidate != reserved && candidate != sharedPort && LoopbackPort(candidate))
            return candidate;
    }
    throw std::runtime_error("Cannot allocate a distinct MiniOS loopback port");
}
std::string VncEndpoint(unsigned controlPort, unsigned sharedPort)
{
    // QEMU takes display numbers, not TCP ports. Its own retry only covers
    // EADDRINUSE, not Windows exclusions. Allow a short retry range if another
    // process takes our port before launch, without crossing QMP or HTTP.
    constexpr unsigned base = 5900;
    const unsigned port = FreePort(sharedPort, base, controlPort);
    unsigned last = (std::min)(65535u, port + 15);
    if (controlPort > port) last = (std::min)(last, controlPort - 1);
    if (sharedPort > port) last = (std::min)(last, sharedPort - 1);
    return "vnc=127.0.0.1:" + std::to_string(port - base) + ",to=" + std::to_string(last - base);
}
struct Qmp
{
    SOCKET sock = INVALID_SOCKET;
    std::string pending;
    unsigned serial = 0;
    ~Qmp() { Close(); }
    void Close() { if (sock != INVALID_SOCKET) closesocket(sock); sock = INVALID_SOCKET; pending.clear(); }
    Json Read()
    {
        for (;;)
        {
            const auto newline = pending.find('\n');
            if (newline != std::string::npos)
            {
                auto line = pending.substr(0, newline);
                pending.erase(0, newline + 1);
                if (!line.empty() && line.back() == '\r') line.pop_back();
                if (!line.empty()) return Json::parse(line);
                continue;
            }
            char buffer[8192];
            const int count = recv(sock, buffer, sizeof(buffer), 0);
            if (count <= 0) throw std::runtime_error("QEMU control connection closed or timed out");
            pending.append(buffer, count);
            if (pending.size() > 1024 * 1024) throw std::runtime_error("Oversized QEMU control response");
        }
    }
    void Connect(unsigned port, HANDLE process, const std::string& expectedName)
    {
        Close();
        const auto limit = Clock::now() + std::chrono::seconds(20);
        sockaddr_in address{}; address.sin_family = AF_INET;
        address.sin_addr.s_addr = htonl(INADDR_LOOPBACK); address.sin_port = htons(u_short(port));
        do
        {
            sock = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
            if (connect(sock, reinterpret_cast<sockaddr*>(&address), sizeof(address)) == 0) break;
            Close();
            if (WaitForSingleObject(process, 50) == WAIT_OBJECT_0)
                throw std::runtime_error("QEMU exited during startup; see qemu.log");
        } while (Clock::now() < limit);
        if (sock == INVALID_SOCKET) throw std::runtime_error("QEMU control startup timeout");
        DWORD timeout = 30000;
        setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO, reinterpret_cast<char*>(&timeout), sizeof(timeout));
        setsockopt(sock, SOL_SOCKET, SO_SNDTIMEO, reinterpret_cast<char*>(&timeout), sizeof(timeout));
        if (!Read().contains("QMP")) throw std::runtime_error("Invalid QEMU greeting");
        Command("qmp_capabilities");
        if (Command("query-name").value("name", "") != expectedName)
            throw std::runtime_error("QEMU process identity mismatch");
    }
    Json Command(const char* name, Json args = Json::object())
    {
        const unsigned id = ++serial;
        std::string data = Json{{"execute", name}, {"arguments", args}, {"id", id}}.dump() + "\n";
        size_t sent = 0;
        while (sent < data.size())
        {
            const int count = send(sock, data.data() + sent, int(data.size() - sent), 0);
            if (count <= 0) throw std::runtime_error("QEMU control send failed");
            sent += count;
        }
        for (unsigned event = 0; event < 4096; ++event)
        {
            auto response = Read();
            if (!response.contains("id") || response["id"] != id) continue;
            if (response.contains("error")) throw std::runtime_error(response["error"].dump());
            return response.at("return");
        }
        throw std::runtime_error("QEMU control event limit");
    }
    std::string Hmp(const std::string& command)
    {
        auto value = Command("human-monitor-command", {{"command-line", command}}).get<std::string>();
        if (value.find("Error") != std::string::npos || value.find("failed") != std::string::npos ||
            value.find("does not support") != std::string::npos)
            throw std::runtime_error(value);
        return value;
    }
};
}

struct Host::Impl
{
    HostConfig config;
    Connected connected;
    Disconnected disconnected;
    Disconnected beforeSave;
    mutable std::mutex mutex;
    std::condition_variable changed;
    std::thread worker;
    HostStatus status;
    bool requested = false, wantOn = false, exiting = false, closed = false;
    unsigned operation = 0, monitorRefresh = 60;
    Handle process, job, profileLock;
    Json manifest, profile;
    fs::path addon, user, disk, metadata, qemu;
    Qmp qmp;
    bool winsock = false;
    RuntimeSettings settings;

    Impl(HostConfig value, Connected on, Disconnected off, Disconnected prepare)
        : config(std::move(value)), connected(std::move(on)), disconnected(std::move(off)),
          // COP_ENGINE_PATCH: COP-ENG-315 - VFS userdata can be relative to the
          // game, while children run in userdata. Resolve this invocation only;
          // no installation path is compiled into the runtime or its manifest.
          addon(fs::absolute(config.addonRoot).lexically_normal()),
          user(fs::absolute(config.userRoot).lexically_normal()),
          disk(user/L"system.qcow2"), metadata(user/L"session.json")
    {
        beforeSave = std::move(prepare);
        WSADATA data{};
        if (WSAStartup(MAKEWORD(2, 2), &data) != 0) throw std::runtime_error("Winsock startup failed");
        winsock = true;
        worker = std::thread([this] { Loop(); });
    }
    ~Impl() { Shutdown(); if (winsock) WSACleanup(); }
    void SetState(PowerState value, const std::string& error = {})
    {
        std::lock_guard<std::mutex> guard(mutex);
        status.state = value; status.error = error;
        if (value == PowerState::Off) {status.processId = 0;status.guestShutdown=false;}
    }
    void EnsureJob()
    {
        if(job.valid())return;
        job.reset(CreateJobObjectW(nullptr,nullptr));
        JOBOBJECT_EXTENDED_LIMIT_INFORMATION limits{};
        limits.BasicLimitInformation.LimitFlags=JOB_OBJECT_LIMIT_KILL_ON_JOB_CLOSE;
        if(!job.valid() || !SetInformationJobObject(job.value,JobObjectExtendedLimitInformation,&limits,sizeof(limits)))
            throw std::runtime_error("Cannot create QEMU lifetime guard");
    }
    void Launch(const fs::path& exe, const std::vector<std::wstring>& args, bool attach, HANDLE& result, unsigned& pid)
    {
        fs::create_directories(user/L"logs");
        const auto logPath = user/L"logs"/L"qemu.log";
        SECURITY_ATTRIBUTES attributes{sizeof(attributes), nullptr, TRUE};
        Handle log(CreateFileW(logPath.c_str(), FILE_APPEND_DATA, FILE_SHARE_READ | FILE_SHARE_WRITE,
            &attributes, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr));
        Handle input(CreateFileW(L"NUL", GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE,
            &attributes, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr));
        if (!log.valid() || !input.valid()) throw std::runtime_error("Cannot open QEMU log");
        std::wstring command = Quote(exe.wstring());
        for (const auto& arg : args) command += L" " + Quote(arg);
        STARTUPINFOW startup{}; startup.cb = sizeof(startup);
        startup.dwFlags = STARTF_USESTDHANDLES | STARTF_USESHOWWINDOW; startup.wShowWindow = SW_HIDE;
        startup.hStdInput = input.value; startup.hStdOutput = log.value; startup.hStdError = log.value;
        PROCESS_INFORMATION info{};
        if (!CreateProcessW(exe.c_str(), command.data(), nullptr, nullptr, TRUE,
            CREATE_NO_WINDOW | CREATE_SUSPENDED, nullptr, user.c_str(), &startup, &info))
            throw std::runtime_error("Cannot launch QEMU runtime");
        Handle childThread(info.hThread);
        if (attach && !AssignProcessToJobObject(job.value, info.hProcess))
        {
            TerminateProcess(info.hProcess, 1); CloseHandle(info.hProcess);
            throw std::runtime_error("Cannot attach QEMU lifetime guard");
        }
        result = info.hProcess; pid = info.dwProcessId;
        // Windows 11 may ignore timer-resolution requests for invisible VMs.
        // Keep QEMU's own timeBeginPeriod request effective in the background.
        // Optional API: older Windows and Wine retain their existing behavior.
        if(attach)
        {
            using SetInfo=BOOL(WINAPI*)(HANDLE,PROCESS_INFORMATION_CLASS,LPVOID,DWORD);
            const auto setInfo=reinterpret_cast<SetInfo>(GetProcAddress(GetModuleHandleW(L"kernel32.dll"),"SetProcessInformation"));
            if(setInfo)
            {
                PROCESS_POWER_THROTTLING_STATE throttle{PROCESS_POWER_THROTTLING_CURRENT_VERSION,
                    PROCESS_POWER_THROTTLING_IGNORE_TIMER_RESOLUTION,0};
                setInfo(info.hProcess,ProcessPowerThrottling,&throttle,sizeof(throttle));
            }
        }
        ResumeThread(childThread.value);
    }
    void Tool(const std::vector<std::wstring>& args)
    {
        EnsureJob();
        Handle child; unsigned pid = 0; HANDLE handle = INVALID_HANDLE_VALUE;
        Launch(qemu.parent_path()/L"qemu-img.exe", args, true, handle, pid); child.reset(handle);
        if (WaitForSingleObject(child.value, 30000) != WAIT_OBJECT_0)
        { TerminateProcess(child.value, 1); throw std::runtime_error("QEMU image operation timed out"); }
        DWORD code = 1; GetExitCodeProcess(child.value, &code);
        if (code) throw std::runtime_error("QEMU image operation failed; see qemu.log");
    }
    void EnsureCapacity(const fs::path& backing)
    {
        const auto capacity=std::uint64_t(settings.diskMiB)*1024*1024;
        if(ImageCapacity(disk)>=capacity)return;
        // Keep the original until the staged conversion, FAT relocation and
        // comparison succeed. Atomic replacement needs no permanent copy.
        FILETIME time{};GetSystemTimeAsFileTime(&time);
        const auto token=(std::uint64_t(time.dwHighDateTime)<<32)|time.dwLowDateTime;
        const auto stem=L"grow-"+std::to_wstring(token);
        const auto raw=user/(stem+L".raw"),pending=user/(stem+L".qcow2");
        if(fs::exists(raw) || fs::exists(pending))throw std::runtime_error("MiniOS expansion staging path is already in use");
        auto discard=[&]{std::error_code error;fs::remove(raw,error);fs::remove(pending,error);};
        try
        {
            Tool({L"convert",L"-f",L"qcow2",L"-O",L"raw",disk.filename().wstring(),raw.filename().wstring()});
            GrowFat32Image(raw,capacity);
            Tool({L"convert",L"-f",L"raw",L"-O",L"qcow2",L"-F",L"qcow2",L"-B",backing.wstring(),
                L"-o",L"lazy_refcounts=off",raw.filename().wstring(),pending.filename().wstring()});
            Tool({L"compare",L"-f",L"raw",L"-F",L"qcow2",raw.filename().wstring(),pending.filename().wstring()});
            if(ImageCapacity(pending)!=capacity)throw std::runtime_error("MiniOS expansion size verification failed");
            Handle file(CreateFileW(pending.c_str(),GENERIC_WRITE,FILE_SHARE_READ,nullptr,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,nullptr));
            if(!file.valid() || !FlushFileBuffers(file.value))throw std::runtime_error("Cannot flush expanded MiniOS disk");
            file.reset();
            if(!MoveFileExW(pending.c_str(),disk.c_str(),MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH))
                throw std::runtime_error("Cannot install expanded MiniOS disk; original preserved");
            profile["snapshot"]="";profile["guestShutdown"]=false;profile["diskMiB"]=settings.diskMiB;
            WriteJson(metadata,profile);discard();
        }
        catch(...){discard();throw;}
    }
    void Start()
    {
        SetState(PowerState::Starting);
        fs::create_directories(user);
        profileLock.reset(CreateFileW((user/L"session.lock").c_str(), GENERIC_READ | GENERIC_WRITE,
            0, nullptr, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr));
        if (!profileLock.valid()) throw std::runtime_error("MiniOS session is already in use");
        manifest = ReadJson(addon/L"data"/L"runtime.json");
        settings = LoadSettings(addon/L"configs"/L"pf_minios.ltx",user/L"settings.ltx");
        if(!settings.targetFps)settings.targetFps=std::clamp(monitorRefresh,30u,240u);
        qemu = addon/L"bin"/L"qemu"/L"qemu-system-x86_64w.exe";
        const auto base = addon/L"data"/L"kolibri-base.qcow2";
        // Keep the qcow2 backing reference portable when addon and userdata
        // share a volume. Cross-volume paths are recalculated at each start.
        const auto relativeBase = fs::relative(base, user);
        const auto backing = relativeBase.empty() ? base : relativeBase;
        const auto qemuHash = Sha256(qemu), baseHash = Sha256(base);
        if (qemuHash != manifest.at("qemuSha256").get<std::string>() ||
            baseHash != manifest.at("baseSha256").get<std::string>())
            throw std::runtime_error("MiniOS runtime files do not match the manifest");
        fs::create_directories(user/L"logs");
        { // One latest-start log, shared by image preparation and the VM.
            Handle log(CreateFileW((user/L"logs"/L"qemu.log").c_str(),GENERIC_WRITE,
                FILE_SHARE_READ|FILE_SHARE_WRITE,nullptr,CREATE_ALWAYS,FILE_ATTRIBUTE_NORMAL,nullptr));
            if(!log.valid())throw std::runtime_error("Cannot open QEMU log");
        }
        Json compatibility{{"abi", 1}, {"qemu", qemuHash}, {"base", baseHash},
            {"machine", manifest.at("machine")}, {"memoryMiB", settings.memoryMiB}, {"cpu", settings.cpu}, {"cpuCores",settings.cpuCores}};
        if (fs::exists(metadata))
        {
            profile = ReadJson(metadata);
            for (const auto* key : {"abi", "base", "machine"})
                if (profile.at("compatibility").at(key) != compatibility.at(key))
                    throw std::runtime_error("MiniOS profile belongs to a different runtime; userdata was preserved");
            const auto priorQemu=profile.at("compatibility").at("qemu").get<std::string>();
            const auto compatible=manifest.value("compatibleQemuSha256",std::vector<std::string>{});
            if(priorQemu!=qemuHash && std::find(compatible.begin(),compatible.end(),priorQemu)==compatible.end())
                throw std::runtime_error("MiniOS RAM profile has not been verified with this QEMU; userdata was preserved");
            if (!fs::exists(disk)) throw std::runtime_error("MiniOS user disk is missing; refusing to replace the session");
        }
        else
        {
            if (fs::exists(disk)) throw std::runtime_error("Unregistered MiniOS disk found; refusing to overwrite it");
            profile = {{"schema", 1}, {"compatibility", compatibility}, {"clean", false}, {"snapshot", ""}};
        }
        const auto snapshot = profile.value("snapshot", "");
        const bool resumeRam = profile.value("clean", false) && (snapshot == "session_a" || snapshot == "session_b");
        const bool guestShutdown = resumeRam && profile.value("guestShutdown", false);
        BootStorage storage;
        // Keep old suspended RAM intact. Persistent /sys takes effect on the
        // next cold boot, never by rolling back a running/suspended guest disk.
        storage.systemOnHdd=settings.systemOnHdd && !resumeRam;
        storage.desktopLinks=storage.systemOnHdd && profile.value("desktopLinksVersion",0u)<1;
        if(storage.systemOnHdd && !fs::exists(disk) && manifest.contains("firstRunSettings"))
            for(const auto& file:manifest.at("firstRunSettings"))
                storage.firstRunSettings.push_back({file.at("name83").get<std::string>(),CheckedAsset(addon/L"data"/Wide(file.at("asset").get<std::string>()),file.at("sha256").get<std::string>())});
        if(!storage.firstRunSettings.empty() && manifest.contains("firstRunSkinSha256"))storage.firstRunSkin=CheckedAsset(addon/L"data"/L"default-skin.bin",manifest.at("firstRunSkinSha256").get<std::string>());
        // QEMU's automatic IDE placement uses the secondary bus with -device.
        // Pin new HDD-system boots to /HD0; retain the old topology when loading
        // an existing RAM checkpoint instead of invalidating that checkpoint.
        const bool primaryIde=resumeRam ? profile.value("primaryIde",false) : storage.systemOnHdd;
        if(storage.systemOnHdd)
        {
            storage.originalDownloader=CheckedAsset(addon/L"data"/L"dl-original.bin",manifest.at("originalDownloaderSha256").get<std::string>());
            storage.persistentDownloader=CheckedAsset(addon/L"data"/L"dl-persistent.bin",manifest.at("persistentDownloaderSha256").get<std::string>());
            if(manifest.contains("originalNetsurfSha256"))
            {
                storage.originalNetsurf=CheckedAsset(addon/L"data"/L"netsurf-original.bin",manifest.at("originalNetsurfSha256").get<std::string>());
                storage.persistentNetsurf=CheckedAsset(addon/L"data"/L"netsurf-persistent.bin",manifest.at("persistentNetsurfSha256").get<std::string>());
                if(manifest.contains("previousNetsurfSha256"))storage.previousNetsurf=CheckedAsset(addon/L"data"/L"netsurf-previous.bin",manifest.at("previousNetsurfSha256").get<std::string>());
                if(manifest.contains("legacyNetsurfLaunchers"))
                {
                    const auto& launchers=manifest.at("legacyNetsurfLaunchers");
                    if(!launchers.is_array() || launchers.size()>8)throw std::runtime_error("Invalid MiniOS launcher history");
                    for(const auto& item:launchers)
                    {
                        const auto asset=item.at("asset").get<std::string>();
                        if(asset.empty() || asset.find_first_not_of("abcdefghijklmnopqrstuvwxyz0123456789-.")!=std::string::npos)throw std::runtime_error("Invalid MiniOS launcher asset name");
                        storage.legacyNetsurfLaunchers.push_back(CheckedAsset(addon/L"data"/Wide(asset),item.at("sha256").get<std::string>()));
                    }
                }
            }
            if(manifest.contains("originalWelcomeSha256"))
            {
                storage.originalWelcome=CheckedAsset(addon/L"data"/L"welcome-original.bin",manifest.at("originalWelcomeSha256").get<std::string>());
                storage.persistentWelcome=CheckedAsset(addon/L"data"/L"welcome-utf8.bin",manifest.at("persistentWelcomeSha256").get<std::string>());
            }
        }
        // Hardware/config changes apply after an explicit power cycle, never
        // by discarding a suspended session during a normal game restart.
        if (resumeRam)
        {
            compatibility=profile.at("compatibility");
            compatibility["cpuCores"]=compatibility.value("cpuCores",1u);
            compatibility["qemu"]=qemuHash;
        }
        auto preset = SelectedDisplay(user/L"screens.ltx");
        DisplayMode mode = preset == "wide" ? settings.wide : settings.crt;
        if(settings.manualDisplay){mode=settings.display;preset="manual";}
        if (resumeRam)
        {
            // Older eng-315 checkpoints predate selectable display modes and
            // always used 1024x768. Do not mislabel their restored framebuffer.
            const auto saved = profile.value("display", Json::object());
            preset = saved.value("preset", "crt");
            mode = {saved.value("width", 1024u), saved.value("height", 768u)};
        }
        { std::lock_guard<std::mutex> guard(mutex); status.displayWidth=mode.width; status.displayHeight=mode.height;
          status.memoryMiB=compatibility.at("memoryMiB").get<unsigned>();status.cpuCores=compatibility.at("cpuCores").get<unsigned>();
          status.targetFps=settings.targetFps;status.guestShutdown=guestShutdown; }
        EnsureJob();
        // The addon may move with the installation. Rebase only after matching the immutable base hash.
        if (!fs::exists(disk))
        {
            Tool({L"create", L"-f", L"qcow2", L"-F", L"qcow2", L"-b", backing.wstring(),
                L"-o", L"lazy_refcounts=off", disk.wstring()});
            WriteJson(metadata, profile);
        }
        else Tool({L"rebase", L"-u", L"-f", L"qcow2", L"-F", L"qcow2", L"-b", backing.wstring(), disk.wstring()});
        if(!resumeRam && settings.systemOnHdd)EnsureCapacity(backing);
        // Factory additions are independent of the immutable qcow2 backing.
        // Updating that backing in place could change unallocated sectors of
        // existing user overlays. Seed checked, missing files while paused.
        const auto factoryVersion=manifest.value("factoryFilesVersion",1u);
        if(storage.systemOnHdd && profile.value("factoryFilesVersion",0u)<factoryVersion && manifest.contains("factoryFiles"))
        {
            const auto& files=manifest.at("factoryFiles");
            if(!factoryVersion || factoryVersion>1000 || !files.is_array() || files.size()>32)throw std::runtime_error("Invalid MiniOS factory files");
            for(const auto& file:files)
            {
                if(file.value("sinceVersion",1u)<=profile.value("factoryFilesVersion",0u))continue;
                const auto name=file.at("name83").get<std::string>(),asset=file.at("asset").get<std::string>();
                const auto directory=file.value("directory83",std::vector<std::string>{});
                if(name.size()!=11 || name.find_first_not_of("ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_ ")!=std::string::npos ||
                    directory.size()>8 || std::any_of(directory.begin(),directory.end(),[](const std::string& part){return part.size()!=11 || part.find_first_not_of("ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_~ ")!=std::string::npos;}) ||
                    asset.empty() || asset.find_first_not_of("abcdefghijklmnopqrstuvwxyz0123456789-.")!=std::string::npos)
                    throw std::runtime_error("Invalid MiniOS factory file name");
                BootStorage::ExtraFile value{name,CheckedAsset(addon/L"data"/Wide(asset),file.at("sha256").get<std::string>(),16*1024*1024),directory};
                value.createDirectories=file.value("createDirectories",false);
                value.addMissing=file.value("addMissing",true);
                if(file.contains("replaceAssets"))
                {
                    const auto& previous=file.at("replaceAssets");
                    if(!previous.is_array() || previous.size()>8 || value.bytes.size()>65536)throw std::runtime_error("Invalid MiniOS factory replacements");
                    for(const auto& item:previous)
                    {
                        const auto asset=item.at("asset").get<std::string>();
                        if(asset.empty() || asset.find_first_not_of("abcdefghijklmnopqrstuvwxyz0123456789-.")!=std::string::npos)throw std::runtime_error("Invalid MiniOS replacement asset name");
                        value.previousVersions.push_back(CheckedAsset(addon/L"data"/Wide(asset),item.at("sha256").get<std::string>()));
                    }
                }
                storage.factoryFiles.push_back(std::move(value));
            }
            if(manifest.contains("factoryBundles"))
            {
                const auto& bundles=manifest.at("factoryBundles");
                if(!bundles.is_array() || bundles.size()>8)throw std::runtime_error("Invalid MiniOS factory bundles");
                for(const auto& bundle:bundles)
                {
                    if(bundle.value("sinceVersion",1u)<=profile.value("factoryFilesVersion",0u))continue;
                    const auto asset=bundle.at("asset").get<std::string>();const auto prefix=bundle.value("directory83",std::vector<std::string>{});
                    if(asset.empty() || asset.find_first_not_of("abcdefghijklmnopqrstuvwxyz0123456789-.")!=std::string::npos || prefix.size()>6 ||
                        std::any_of(prefix.begin(),prefix.end(),[](const std::string& p){return p.size()!=11 || p.find_first_not_of("ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-~ ")!=std::string::npos;}))throw std::runtime_error("Invalid MiniOS factory bundle path");
                    auto files=FactoryBundle(addon/L"data"/Wide(asset),bundle.at("sha256").get<std::string>(),prefix);
                    if(storage.factoryFiles.size()+files.size()>2048)throw std::runtime_error("MiniOS factory bundles are oversized");
                    for(auto& file:files)storage.factoryFiles.push_back(std::move(file));
                }
            }
        }
        // COP_ENGINE_PATCH: COP-ENG-315 - data-driven, one-time desktop additions.
        const auto shortcutVersion=manifest.value("desktopShortcutsVersion",0u);
        if(storage.systemOnHdd && profile.value("desktopShortcutsVersion",0u)<shortcutVersion && manifest.contains("desktopShortcuts"))
        {
            const auto& links=manifest.at("desktopShortcuts");
            if(!shortcutVersion || shortcutVersion>1000 || !links.is_array() || links.size()>16)throw std::runtime_error("Invalid MiniOS desktop shortcuts");
            auto valid=[](const std::string& value){return value.size()<=256 && std::all_of(value.begin(),value.end(),[](unsigned char c){return c>=32 && c<127;});};
            for(const auto& link:links)
            {
                if(link.value("sinceVersion",1u)<=profile.value("desktopShortcutsVersion",0u))continue;
                BootStorage::DesktopShortcut value{link.at("name").get<std::string>(),link.at("path").get<std::string>(),link.value("param",std::string{}),link.at("icon").get<unsigned>(),link.at("x").get<unsigned>(),link.at("y").get<unsigned>()};
                if(value.name.empty() || value.path.empty() || !valid(value.name) || !valid(value.path) || !valid(value.param) || value.icon>65535 || value.x>4096 || value.y>4096)throw std::runtime_error("Invalid MiniOS desktop shortcut");
                storage.desktopShortcuts.push_back(std::move(value));
            }
        }
        const auto textPatchVersion=manifest.value("textPatchVersion",0u);
        if(storage.systemOnHdd && manifest.contains("textPatches"))
        {
            const auto& patches=manifest.at("textPatches");
            if(!textPatchVersion || textPatchVersion>1000 || !patches.is_array() || patches.size()>64)throw std::runtime_error("Invalid MiniOS text patches");
            for(const auto& patch:patches)
            {
                if(patch.value("once",false) && patch.value("sinceVersion",1u)<=profile.value("textPatchVersion",0u))continue;
                BootStorage::TextPatch value{patch.at("path83").get<std::vector<std::string>>(),patch.at("from").get<std::string>(),patch.at("to").get<std::string>()};
                value.unlessContains=patch.value("unlessContains",std::string{});
                if(value.path.empty() || value.path.size()>8 || value.from.empty() || value.from.size()>2048 || value.to.size()>4096 || value.unlessContains.size()>256 || value.from==value.to ||
                    std::any_of(value.path.begin(),value.path.end(),[](const std::string& part){return part.size()!=11 || part.find_first_not_of("ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_~ ")!=std::string::npos;}))
                    throw std::runtime_error("Invalid MiniOS text patch");
                storage.textPatches.push_back(std::move(value));
            }
        }
        if(storage.systemOnHdd && profile.value("browserArchiveVersion",0u)<1 && manifest.contains("browserArchiveSha256"))
        {
            storage.browserArchive=CheckedAsset(addon/L"data"/L"netsurf-package.7z",manifest.at("browserArchiveSha256").get<std::string>(),16*1024*1024);
        }
        if(!resumeRam && settings.systemOnHdd && profile.value("guestFilesVersion",0u)<1 && manifest.contains("factoryGames"))
        {
            for(const auto& file:manifest.at("factoryGames"))
            {
                const auto name=file.at("name83").get<std::string>();
                const auto asset=file.at("asset").get<std::string>();
                if(name.size()!=11||asset.find_first_not_of("abcdefghijklmnopqrstuvwxyz0123456789-.")!=std::string::npos)
                    throw std::runtime_error("Invalid MiniOS factory asset name");
                storage.games.push_back({name,CheckedAsset(addon/L"data"/Wide(asset),file.at("sha256").get<std::string>())});
            }
        }
        const unsigned controlPort = FreePort(settings.sharedPort);
        const std::string name = "PF-MiniOS-" + std::to_string(GetCurrentProcessId()) + "-" + std::to_string(controlPort);
        // The child's working directory is user. A relative filename avoids
        // repeating userdata and keeps non-ASCII installation paths out of the
        // Windows command-line JSON/locale conversion boundary.
        const Json node{{"driver", "qcow2"}, {"node-name", "minios"},
            {"file", {{"driver", "file"}, {"filename", Narrow(disk.filename())}}}};
        const auto firmware = qemu.parent_path()/L"share";
        const auto relativeFirmware = fs::relative(firmware, user);
        // Old RAM checkpoints keep their original ROM. A cold boot opts into
        // the addon ROM whose VBE table also contains the 960x540 preset.
        const bool customVideoRom=manifest.contains("vgaRomSha256") &&
            (!resumeRam || profile.value("customVideoRom",false));
        if(customVideoRom && Sha256(firmware/L"vgabios-minios.bin")!=manifest.at("vgaRomSha256").get<std::string>())
            throw std::runtime_error("MiniOS video firmware does not match the manifest");
        // COP_ENGINE_PATCH: COP-ENG-315 - use the working guest HDA driver on
        // cold boot, while retaining the AC97 topology of legacy RAM snapshots.
        const auto audioDevice=resumeRam?profile.value("audioDevice",std::string("ac97")):settings.audioDevice;
        if(audioDevice!="hda" && audioDevice!="ac97")throw std::runtime_error("Unknown MiniOS checkpoint audio device");
        std::vector<std::wstring> args = {
            L"-name", Wide(name), L"-L", (relativeFirmware.empty() ? firmware : relativeFirmware).wstring(),
            L"-machine", Wide(manifest.at("machine").get<std::string>() + ",pcspk-audiodev=minios_audio"),
            L"-accel", Wide("tcg,thread=multi,tb-size=" + std::to_string(settings.translationCacheMiB)),
            L"-cpu", Wide(compatibility.at("cpu").get<std::string>()), L"-smp", std::to_wstring(compatibility.at("cpuCores").get<unsigned>()), L"-m", std::to_wstring(compatibility.at("memoryMiB").get<unsigned>()),
            L"-vga", L"vmware", L"-usb", L"-device", L"usb-tablet",
            L"-nic", L"user,model=rtl8139", L"-audiodev", L"none,id=minios_audio",
            L"-rtc", L"base=localtime",
            L"-display", Wide(VncEndpoint(controlPort, settings.sharedPort) + ",audiodev=minios_audio" +
                (manifest.value("displayFpsOption",false) ? ",fps="+std::to_string(settings.targetFps) : "")),
            L"-qmp", Wide("tcp:127.0.0.1:" + std::to_string(controlPort) + ",server=on,wait=off"),
            L"-blockdev", Wide(node.dump()), L"-device", Wide(std::string("ide-hd,drive=minios,bootindex=0,share-rw=on")+
                (primaryIde ? ",bus=ide.0,unit=0" : "")),
            // Guest OS shutdown stops the guest, not the physical in-game PC.
            L"-no-shutdown", L"-boot", L"order=c", L"-monitor", L"none", L"-serial", L"none", L"-S"
        };
        if(audioDevice=="hda")args.insert(args.end(),{L"-device",L"intel-hda,id=minios_hda",L"-device",L"hda-output,bus=minios_hda.0,audiodev=minios_audio"});
        else args.insert(args.end(),{L"-device",L"AC97,audiodev=minios_audio"});
        if(customVideoRom){args.push_back(L"-global");args.push_back(L"vmware-svga.romfile=vgabios-minios.bin");}
        HANDLE child = INVALID_HANDLE_VALUE; unsigned pid = 0;
        Launch(qemu, args, true, child, pid); process.reset(child);
        { std::lock_guard<std::mutex> guard(mutex); status.processId = pid; }
        qmp.Connect(controlPort, process.value, name);
        const unsigned videoPort = unsigned(std::stoul(qmp.Command("query-vnc").at("service").get<std::string>()));
        if (resumeRam) qmp.Hmp("loadvm " + snapshot);
        else
        {
            // This temporary export exists only while the vCPU is paused.
            // Remove it before the guest can access its FAT filesystem.
            const auto port = FreePort(settings.sharedPort);
            qmp.Command("nbd-server-start", {{"addr", {{"type", "inet"}, {"data", {{"host", "127.0.0.1"}, {"port", std::to_string(port)}}}}}});
            qmp.Command("block-export-add", {{"type", "nbd"}, {"id", "minios-display"}, {"node-name", "minios"}, {"name", "minios"}, {"writable", true}});
            ConfigureBootDisplay(port, mode.width, mode.height, storage);
            qmp.Command("block-export-del", {{"id", "minios-display"}, {"mode", "hard"}});
            qmp.Command("nbd-server-stop");
            if(storage.systemOnHdd)profile["hddSystem"]=true;
            if(!storage.games.empty())profile["guestFilesVersion"]=1;
            if(storage.desktopLinks)profile["desktopLinksVersion"]=1;
            if(storage.systemOnHdd && manifest.contains("desktopShortcuts"))profile["desktopShortcutsVersion"]=shortcutVersion;
            if(!storage.browserArchive.empty())profile["browserArchiveVersion"]=1;
            if(storage.systemOnHdd)profile["browserDownloadsVersion"]=2;
            if(storage.systemOnHdd && manifest.contains("factoryFiles"))profile["factoryFilesVersion"]=factoryVersion;
            if(!storage.textPatches.empty())profile["textPatchVersion"]=textPatchVersion;
        }
        profile["display"] = {{"preset", preset}, {"width", mode.width}, {"height", mode.height}};
        profile["guestShutdown"] = guestShutdown;
        profile["primaryIde"] = primaryIde;
        profile["customVideoRom"] = customVideoRom;
        profile["audioDevice"] = audioDevice;
        profile["compatibility"] = compatibility;
        profile["clean"] = false;
        WriteJson(metadata, profile);
        TryRetireCheckpoints(resumeRam?snapshot:std::string{});
        if (connected) connected(videoPort);
        if (!guestShutdown) qmp.Command("cont");
        SetState(PowerState::Running);
        PruneStorageHistory(user);
    }
    std::vector<std::string> RamCheckpoints()
    {
        for(const auto& block:qmp.Command("query-block"))
        {
            if(!block.contains("inserted"))continue;
            const auto& image=block.at("inserted").at("image");
            if(fs::u8path(image.at("filename").get<std::string>()).filename()!=disk.filename())continue;
            std::vector<std::string> tags;
            for(const auto& snapshot:image.value("snapshots",Json::array()))
            {
                const auto name=snapshot.value("name",std::string{});
                if(name=="session_a" || name=="session_b")tags.push_back(name);
            }
            return tags;
        }
        throw std::runtime_error("Cannot inspect MiniOS RAM checkpoint storage");
    }
    void TryRetireCheckpoints(const std::string& keep) noexcept
    {
        try {for(const auto& tag:RamCheckpoints())if(tag!=keep)qmp.Hmp("delvm "+tag);}
        catch(const std::exception& error){OutputDebugStringA(error.what());}
    }
    void Stop(bool preserveRam,bool publishOff = true)
    {
        if (!process.valid()) { Cleanup(); SetState(PowerState::Off); return; }
        if (WaitForSingleObject(process.value, 0) == WAIT_OBJECT_0)
        { const auto error=UnexpectedExit(process.value);Cleanup(); SetState(PowerState::Error,error); return; }
        SetState(PowerState::Saving);
        if (beforeSave) beforeSave();
        const bool guestShutdown=profile.value("guestShutdown", false) ||
            qmp.Command("query-status").value("status", "") == "shutdown";
        qmp.Command("stop");
        if (preserveRam && settings.resumeOnExit)
        {
            const std::string tag = profile.value("snapshot", "") == "session_a" ? "session_b" : "session_a";
            try
            {
                const auto prior=RamCheckpoints();
                if(std::find(prior.begin(),prior.end(),tag)!=prior.end())qmp.Hmp("delvm "+tag);
                qmp.Hmp("savevm " + tag);
                const auto saved=RamCheckpoints();
                if(std::find(saved.begin(),saved.end(),tag)==saved.end())throw std::runtime_error("MiniOS RAM checkpoint was not saved");
            }
            catch (...) { try { qmp.Command("cont"); } catch (...) {} throw; }
            profile["snapshot"] = tag;
            profile["guestShutdown"] = guestShutdown;
        }
        else { profile["snapshot"] = ""; profile["guestShutdown"] = false; }
        // Commit the new checkpoint pointer before retiring the process. A failed
        // quit stays dirty, so the next start never rolls disk writes back silently.
        profile["clean"] = false;
        WriteJson(metadata, profile);
        // A/B is only a transaction while saving. Once the new pointer is
        // committed, retire the previous RAM image instead of keeping history.
        TryRetireCheckpoints(profile.value("snapshot",std::string{}));
        if (disconnected) disconnected();
        // QEMU may close QMP before its final reply is flushed. A confirmed
        // successful process exit is the acknowledgement in that case.
        try {qmp.Command("quit");}
        catch(...)
        {
            DWORD code=1;
            if(WaitForSingleObject(process.value,15000)!=WAIT_OBJECT_0 ||
                !GetExitCodeProcess(process.value,&code) || code!=0)throw;
        }
        if (WaitForSingleObject(process.value, 15000) != WAIT_OBJECT_0)
            throw std::runtime_error("QEMU did not finish shutting down");
        DWORD code=1;
        if(!GetExitCodeProcess(process.value,&code) || code!=0)throw std::runtime_error(UnexpectedExit(process.value));
        profile["clean"] = true;
        WriteJson(metadata, profile);
        Cleanup();
        if(publishOff)SetState(PowerState::Off);
    }
    void ResetSystem()
    {
        // Explicit factory reset discards the OS session, with no reset archive.
        // Validate its replacement first; client preferences are separate files.
        fs::create_directories(user);
        profileLock.reset(CreateFileW((user/L"session.lock").c_str(),GENERIC_READ|GENERIC_WRITE,0,nullptr,OPEN_ALWAYS,FILE_ATTRIBUTE_NORMAL,nullptr));
        if(!profileLock.valid())throw std::runtime_error("MiniOS session is already in use");
        const auto factory=ReadJson(addon/L"data"/L"runtime.json");
        if(Sha256(addon/L"data"/L"kolibri-base.qcow2")!=factory.at("baseSha256").get<std::string>() ||
            Sha256(addon/L"bin"/L"qemu"/L"qemu-system-x86_64w.exe")!=factory.at("qemuSha256").get<std::string>())
            throw std::runtime_error("MiniOS factory reset files do not match the manifest; session preserved");
        for(const auto& path:{disk,metadata})
            if(fs::exists(path) && !PlainPath(path,false))throw std::runtime_error("Invalid MiniOS reset target; session preserved");
        fs::remove(disk);fs::remove(metadata);
        PruneStorageHistory(user);
        profileLock.reset();
    }
    void Cleanup()
    {
        if (disconnected) disconnected();
        qmp.Close(); process.reset(); job.reset(); profileLock.reset();
        std::lock_guard<std::mutex> guard(mutex); status.processId = 0;
    }
    void Loop()
    {
        for (;;)
        {
            bool on = false, finish = false;unsigned action=0;
            {
                std::unique_lock<std::mutex> guard(mutex);
                changed.wait_for(guard, std::chrono::milliseconds(250), [this] { return requested || exiting; });
                if (!requested && !exiting)
                {
                    guard.unlock();
                    if(process.valid())
                    {
                        if(WaitForSingleObject(process.value,0)==WAIT_OBJECT_0)
                        {const auto error=UnexpectedExit(process.value);Cleanup();SetState(PowerState::Error,error);}
                        else try
                        {
                            // loadvm restores a shut-down checkpoint as paused;
                            // keep its explicit shutdown stamp until a cold boot.
                            const bool stopped=profile.value("guestShutdown",false) ||
                                qmp.Command("query-status").value("status","")=="shutdown";
                            std::lock_guard<std::mutex> stateGuard(mutex);status.guestShutdown=stopped;
                        }
                        catch(const std::exception& error){SetState(PowerState::Error,error.what());}
                    }
                    continue;
                }
                on = wantOn && !exiting; finish = exiting;action=finish?0:operation;operation=0;requested = false;
            }
            try
            {
                if(action)
                {
                    if(process.valid())Stop(false,false);
                    if(action==2)ResetSystem();
                    bool closing=false;{std::lock_guard<std::mutex> guard(mutex);closing=exiting;}
                    if(on && !closing)Start();else {Cleanup();SetState(PowerState::Off);}
                }
                else if (on && !process.valid()) Start();
                else if (!on) Stop(finish);
            }
            catch (const std::exception& error)
            {
                // Keep a live VM after a save failure. The user can retry R.
                if (!process.valid() || WaitForSingleObject(process.value, 0) == WAIT_OBJECT_0 ||
                    Status().state == PowerState::Starting) Cleanup();
                SetState(PowerState::Error, error.what());
            }
            if (finish) { Cleanup(); break; }
        }
    }
    HostStatus Status() const { std::lock_guard<std::mutex> guard(mutex); return status; }
    void Power(bool on,unsigned refresh)
    {
        std::lock_guard<std::mutex> guard(mutex);
        if (exiting || status.state == PowerState::Starting || status.state == PowerState::Saving) return;
        monitorRefresh=refresh;wantOn = on;operation=0; requested = true; changed.notify_one();
    }
    bool Restart(bool resetSystem,unsigned refresh)
    {
        std::lock_guard<std::mutex> guard(mutex);
        if(exiting || status.state==PowerState::Starting || status.state==PowerState::Saving ||
            (!resetSystem && status.state!=PowerState::Running))return false;
        monitorRefresh=refresh;wantOn=process.valid();operation=resetSystem?2:1;requested=true;
        status.state=PowerState::Saving;changed.notify_one();return true;
    }
    void Shutdown()
    {
        { std::lock_guard<std::mutex> guard(mutex); if (closed) return; exiting = true; changed.notify_one(); }
        if (worker.joinable()) worker.join();
        closed = true;
    }
};
Host::Host(HostConfig config, Connected on, Disconnected off, Disconnected prepare)
    : impl(new Impl(std::move(config), std::move(on), std::move(off), std::move(prepare))) {}
Host::~Host() = default;
void Host::Power(bool on,unsigned refresh) { impl->Power(on,refresh); }
bool Host::Restart(bool resetSystem,unsigned refresh) { return impl->Restart(resetSystem,refresh); }
HostStatus Host::Status() const { return impl->Status(); }
void Host::Shutdown() { impl->Shutdown(); }
}
