#pragma once
// COP_ENGINE_PATCH: COP-ENG-315 - grow only a private cold-boot disk candidate.
#include <cstdint>
#include <filesystem>
namespace PFMiniOS
{
void GrowFat32Image(const std::filesystem::path& candidate,std::uint64_t bytes);
}
