#pragma once

#include "../xrCore/UTF8Text.h"

#ifdef IXR_WINDOWS
#include <lmcons.h>
#endif

// COP_ENGINE_PATCH: COP-ENG-290 - join the user name and save label only after UTF-8 conversion.
inline std::string automatic_save_user_name()
{
    std::string name;
#ifdef IXR_WINDOWS
    wchar_t user[UNLEN + 1];
    DWORD capacity = UNLEN + 1;
    if (GetUserNameW(user, &capacity))
    {
        char utf8[UNLEN * 3 + 1];
        const int size = WideCharToMultiByte(CP_UTF8, WC_ERR_INVALID_CHARS, user, -1,
            utf8, sizeof(utf8), nullptr, nullptr);
        if (size > 1)
            name.assign(utf8, size - 1);
    }
#endif
    if (name.empty())
        name = UTF8Text::Normalize(Core.UserName);

    // Retain the original byte budget for the prefix in save and server command buffers.
    name.resize(UTF8Text::Prefix(name, sizeof(Core.UserName) - 1));
    return name;
}
