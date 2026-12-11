#pragma once
// COP_ENGINE_PATCH: COP-ENG-315 - bounded boot-volume edits while vCPU is paused.
#include <vector>
#include <string>
namespace PFMiniOS
{
struct BootStorage
{
    bool systemOnHdd = false;
    std::vector<unsigned char> originalDownloader, persistentDownloader;
    std::vector<unsigned char> originalNetsurf, persistentNetsurf, previousNetsurf;
    std::vector<std::vector<unsigned char>> legacyNetsurfLaunchers;
    std::vector<unsigned char> originalWelcome, persistentWelcome;
    struct ExtraFile
    {
        std::string name;
        std::vector<unsigned char> bytes;
        std::vector<std::string> directory;
        bool createDirectories = false, addMissing = true;
        std::vector<std::vector<unsigned char>> previousVersions;
    };
    struct DesktopShortcut {std::string name,path,param;unsigned icon=0,x=0,y=0;};
    struct TextPatch {std::vector<std::string> path;std::string from,to,unlessContains;};
    std::vector<ExtraFile> games;
    std::vector<ExtraFile> factoryFiles;
    std::vector<TextPatch> textPatches;
    std::vector<DesktopShortcut> desktopShortcuts;
    std::vector<ExtraFile> firstRunSettings;
    std::vector<unsigned char> firstRunSkin;
    std::vector<unsigned char> browserArchive;
    bool desktopLinks=false;
};
void ConfigureBootDisplay(unsigned port, unsigned width, unsigned height, const BootStorage& storage = {});
}
