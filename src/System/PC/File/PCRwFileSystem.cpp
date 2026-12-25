#include "PCRwFileSystem.hpp"

#include "System/PC/PCTypedefs.hpp"

#include "rtfsyst.h"

/* check if "rtfsystwin32.h" already inlined in "rtfsyst.h" */
#if !(defined(WIN_FS_MAX_PATH_LENGTH) || defined(WIN_SECTOR_SIZE))
#include "rtfsystwin32.h"
#endif /* !(defined(WIN_FS_MAX_PATH_LENGTH) || defined(WIN_SECTOR_SIZE)) */


bool CPCRwFileSystem::Initialize(void)
{
    wchar_t cwd[MAX_PATH]={};
    const DWORD len=GetCurrentDirectoryW(COUNT_OF(cwd),cwd);
    if (len<2 || len>=COUNT_OF(cwd) || cwd[1]!=L':') return false;
    char szDrive[]={static_cast<char>(cwd[0]),':','\0'};

    char fsName[] = "PC";
    RtFileSystem* pWinFS = RtWinFSystemInit(4, szDrive, fsName);
    if (!pWinFS)
        return false;

    return (RtFSManagerRegister(pWinFS) > 0);
};


void CPCRwFileSystem::Terminate(void)
{
    ;
};
