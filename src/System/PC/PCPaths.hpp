#pragma once

#include "PCTypedefs.hpp"
#include <shellapi.h>
#include <string>
#include <cwchar>
#pragma comment(lib, "shell32.lib")

namespace PCPaths
{
    inline std::wstring ModuleFile()
    {
        std::wstring name(MAX_PATH,L'\0');
        while (name.size()<=32768)
        {
            const DWORD size=GetModuleFileNameW(nullptr,&name[0],static_cast<DWORD>(name.size()));
            if (!size) break;
            if (size<name.size()) { name.resize(size); return name; }
            if (name.size()==32768) break;
            name.resize(name.size()>16384 ? 32768 : name.size()*2);
        }
        return {};
    }

    // Set the Unicode working directory before starting the logger, audio or
    // file systems. The legacy libraries only need ASCII relative filenames.
    inline bool EnterGameDirectory()
    {
        std::wstring folder=ModuleFile();
        const auto sep=folder.find_last_of(L"\\/");
        if (sep==std::wstring::npos) return false;
        folder.resize(sep+1);

        int count=0;
        LPWSTR* args=CommandLineToArgvW(GetCommandLineW(),&count);
        if (!args) return false;
        for (int i=1;i<count;++i)
        {
            if (std::wcsncmp(args[i],L"-afspath=",9)!=0) continue;
            folder=args[i]+9;
            break;
        }
        LocalFree(args);
        return !folder.empty() && SetCurrentDirectoryW(folder.c_str())!=FALSE;
    }
}
