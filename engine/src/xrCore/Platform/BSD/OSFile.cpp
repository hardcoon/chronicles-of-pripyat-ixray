#include "stdafx.h"

bool Platform::Stat(const char* path, std::uint64_t& size, time_t& time)
{
    struct stat st = {};
    if (stat(Platform::ValidPath(path), &st) != 0)
        return false;

    size = st.st_size;
    time = st.st_mtime;
    return true;
}