#pragma once
// COP_ENGINE_PATCH: COP-ENG-315 - addon-owned runtime settings, read at VM start.
#include <algorithm>
#include <cctype>
#include <filesystem>
#include <fstream>
#include <map>
#include <stdexcept>
#include <string>

namespace PFMiniOS
{
struct DisplayMode { unsigned width = 1024, height = 768; };
struct RuntimeSettings
{
    unsigned memoryMiB = 256;
    unsigned translationCacheMiB = 128;
    unsigned cpuCores = 2, targetFps = 60;
    DisplayMode display{960,540};
    bool manualDisplay = false;
    std::string cpu = "max";
    std::string audioDevice = "hda";
    unsigned audioQueueMs=300,audioPrebufferMs=100,audioOutputMs=100;
    unsigned sharedPort = 17695;
    bool resumeOnExit = true;
    bool systemOnHdd = false;
    unsigned diskMiB = 512;
    DisplayMode crt{1024, 768}, wide{1280, 720};
};
inline std::map<std::string,std::string> ReadSettings(const std::filesystem::path& path)
{
    std::map<std::string,std::string> values;
    std::ifstream file(path, std::ios::binary);
    if (!file) return values;
    if (std::filesystem::file_size(path) > 65536) throw std::runtime_error("MiniOS config exceeds 64 KiB");
    auto trim = [](std::string value) {
        const auto first = value.find_first_not_of(" \t\r\n");
        return first == std::string::npos ? std::string() : value.substr(first, value.find_last_not_of(" \t\r\n") - first + 1);
    };
    std::string section, line;
    while (std::getline(file, line))
    {
        line = trim(line.substr(0, line.find_first_of(";#")));
        if (line.empty()) continue;
        if (line.front() == '[' && line.back() == ']') { section = trim(line.substr(1, line.size() - 2)); continue; }
        const auto split = line.find('=');
        if (split != std::string::npos) values[section + "." + trim(line.substr(0, split))] = trim(line.substr(split + 1));
    }
    return values;
}
inline RuntimeSettings LoadSettings(const std::filesystem::path& path,const std::filesystem::path& user = {})
{
    RuntimeSettings result;
    auto values=ReadSettings(path);
    if(!user.empty())
    {
        const auto preferences=ReadSettings(std::filesystem::exists(user) ? user : std::filesystem::path(user.wstring()+L".prev"));
        for(const auto* key:{"vm.memory_mb","vm.cpu_cores","vm.width","vm.height","vm.target_fps"})
        {
            const auto found=preferences.find(key);
            if(found!=preferences.end())values[key]=found->second;
        }
    }
    auto number = [&](const char* key, unsigned fallback, unsigned low, unsigned high, bool strict = true) {
        const auto found = values.find(key);
        if (found == values.end()) return fallback;
        try { size_t end = 0; const auto value = std::stoul(found->second, &end);
            if (end == found->second.size() && value >= low && value <= high) return unsigned(value); }
        catch (...) {}
        if (!strict) return fallback;
        throw std::runtime_error(std::string("Invalid MiniOS config value: ") + key);
    };
    // The optional HTTP bridge is configured by Lua. A bad value must not prevent boot.
    result.sharedPort = number("shared.port", result.sharedPort, 1024, 65535, false);
    result.memoryMiB = number("vm.memory_mb", 256, 64, 1024);
    result.translationCacheMiB = number("vm.tcg_cache_mb", 128, 16, 1024);
    result.diskMiB=number("storage.disk_mb",512,128,4096);
    result.cpuCores=number("vm.cpu_cores",2,1,4);
    result.targetFps=number("vm.target_fps",60,0,240);
    result.manualDisplay=values.count("vm.width") && values.count("vm.height");
    result.display={number("vm.width",960,640,1920),number("vm.height",540,480,1200)};
    result.crt = {number("display_crt.width", 1024, 640, 1920), number("display_crt.height", 768, 480, 1200)};
    result.wide = {number("display_wide.width", 1280, 640, 1920), number("display_wide.height", 720, 480, 1200)};
    if (values.count("vm.cpu"))
    {
        result.cpu = values["vm.cpu"];
        if (result.cpu.empty() || result.cpu.size() > 64 || result.cpu.find_first_not_of("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_+-") != std::string::npos)
            throw std::runtime_error("Invalid MiniOS CPU model");
    }
    if (values.count("vm.resume_on_game_exit"))
    {
        const auto& value = values["vm.resume_on_game_exit"];
        result.resumeOnExit = value != "false" && value != "off" && value != "0";
    }
    if(values.count("audio.device"))
    {
        result.audioDevice=values["audio.device"];
        if(result.audioDevice!="hda" && result.audioDevice!="ac97")throw std::runtime_error("Invalid MiniOS audio device");
    }
    result.audioQueueMs=number("audio.queue_ms",300,100,1000);
    result.audioPrebufferMs=number("audio.prebuffer_ms",100,0,result.audioQueueMs);
    result.audioOutputMs=number("audio.output_buffer_ms",100,20,500);
    if (values.count("storage.system_on_hdd"))
    {
        const auto& value = values["storage.system_on_hdd"];
        if(value=="true" || value=="on" || value=="1")result.systemOnHdd=true;
        else if(value!="false" && value!="off" && value!="0")throw std::runtime_error("Invalid MiniOS storage setting");
    }
    return result;
}
inline std::string SelectedDisplay(const std::filesystem::path& registry)
{
    std::ifstream file(registry, std::ios::binary);
    std::string line;
    while (std::getline(file, line))
        if (line == "DISPLAY wide" || line == "DISPLAY wide\r") return "wide";
    return "crt";
}
}
