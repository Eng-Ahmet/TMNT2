#include "Game/System/SaveLoad/SaveLoadTMNT2.hpp"
#include "Game/System/SaveLoad/SaveLoadData.hpp"

namespace Lan
{
    namespace
    {
        static_assert(sizeof(CGameRecord::RAWDATA)==0x464,"Update LAN record protocol");
        // ADXFIC keeps files at the root of the game directory open.
        // The subdirectory allows atomic replacement after a restart.
        const wchar_t* const storyPath=L"coop\\tmntlan.dat";
        const wchar_t* const oldStoryPath=L"tmntlan.dat";
        int saveStatus=0;
        bool firstStoryWrite=true;

        bool ReadStory(CGameRecord::RAWDATA& record,bool allowEmpty)
        {
            // Validate the fixed size before any checksum code walks a file.
            struct File { unsigned version, size, checksum; TMNT2_SAVE_DATA data; };
            static_assert(sizeof(File)==1412,"Save format changed");
            File disk={};
            HANDLE h=CreateFileW(storyPath,GENERIC_READ,FILE_SHARE_READ,nullptr,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,nullptr);
            if (h==INVALID_HANDLE_VALUE && (GetLastError()==ERROR_FILE_NOT_FOUND || GetLastError()==ERROR_PATH_NOT_FOUND))
                h=CreateFileW(oldStoryPath,GENERIC_READ,FILE_SHARE_READ,nullptr,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,nullptr);
            if (h==INVALID_HANDLE_VALUE) return allowEmpty && GetLastError()==ERROR_FILE_NOT_FOUND;
            DWORD n=0;
            LARGE_INTEGER length={};
            const bool read=GetFileSizeEx(h,&length) && length.QuadPart==sizeof(disk) &&
                ReadFile(h,&disk,sizeof(disk),&n,nullptr) && n==sizeof(disk);
            CloseHandle(h);
            if (!read || disk.size!=sizeof(disk) || disk.version!=3) return false;
            CSaveLoadData file;
            file.Initialize(&disk,sizeof(disk));
            const bool valid=file.IsValid();
            file.Terminate();
            if (valid) record=disk.data.m_record;
            return valid;
        }

        bool WritePending(const wchar_t* path,const TMNT2_SAVE_DATA& snapshot)
        {
            CSaveLoadData save;
            save.SetData(3,&snapshot,sizeof(snapshot));
            const HANDLE h=CreateFileW(path,GENERIC_WRITE,0,nullptr,CREATE_NEW,FILE_ATTRIBUTE_NORMAL,nullptr);
            DWORD n=0;
            bool ok=h!=INVALID_HANDLE_VALUE;
            if (ok)
            {
                ok=WriteFile(h,save.GetData(),save.GetSize(),&n,nullptr) && n==save.GetSize() && FlushFileBuffers(h);
                CloseHandle(h);
                if (!ok) DeleteFileW(path);
            }
            save.Terminate();
            return ok;
        }
    }

    int SaveStatus() { return saveStatus; }

    bool LoadStory(CSaveLoadDataBase* file)
    {
        TMNT2_SAVE_DATA snapshot={};
        CGameData::Save(snapshot);
        const bool ok=guest || ReadStory(snapshot.m_record,!file);
        // Only the shared record travels. Keyboard, video and machine options stay local.
        const bool hostValid=Exchange(3,ok?1:0,&snapshot.m_record)!=0;
        if (failed || !Together(4,hostValid && snapshot.IsValid()))
        {
            OUTPUT("[LAN] Invalid story checkpoint, leaving existing saves intact\n");
            return false;
        }
        if (file)
        {
            file->SetData(3,&snapshot,sizeof(snapshot));
            return true;
        }
        CGameData::Load(snapshot);
        OUTPUT("[LAN] Story loaded, continue=%d\n",int(!CGameData::IsNewGame()));
        return true;
    }

    bool SaveStory()
    {
        if (!active || lobby || failed) return false;
        TMNT2_SAVE_DATA snapshot={};
        CGameData::Save(snapshot);
        // Use the host's canonical timestamps and rewards. Never install a
        // partial write or replace the solo file, even on a network failure.
        if (!Exchange(3,1,&snapshot.m_record) || failed) return false;
        wchar_t pending[96]={},backup[96]={};
        const auto pid=GetCurrentProcessId();
        swprintf_s(pending,L"coop\\tmntlan.%lu.%lu.tmp",pid,GetTickCount());
        swprintf_s(backup,L"coop\\tmntlan.before-%lu-%llu.dat",pid,GetTickCount64());
        const bool directory=CreateDirectoryW(L"coop",nullptr) || GetLastError()==ERROR_ALREADY_EXISTS;
        const bool prepared=directory && snapshot.IsValid() && WritePending(pending,snapshot);
        if (!Together(4,prepared))
        {
            if (prepared) DeleteFileW(pending);
            saveStatus=-1;
            OUTPUT("[LAN] Checkpoint prepare failed, previous saves kept\n");
            return false;
        }
        const bool exists=GetFileAttributesW(storyPath)!=INVALID_FILE_ATTRIBUTES;
        const bool backed=!exists || !firstStoryWrite || CopyFileW(storyPath,backup,TRUE)!=FALSE;
        bool saved=false;
        for (unsigned attempt=0;backed && attempt<6;++attempt)
        {
            if (MoveFileExW(pending,storyPath,MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH))
            {
                saved=true;
                break;
            }
            const auto error=GetLastError();
            OUTPUT("[LAN] Commit error %lu attempt=%u\n",error,attempt);
            if (error!=ERROR_ACCESS_DENIED && error!=ERROR_SHARING_VIOLATION) break;
            if (attempt<5) Sleep(20u<<attempt);
        }
        if (saved) firstStoryWrite=false;
        else DeleteFileW(pending);
        const bool all=Together(5,saved);
        saveStatus=all?1:-1;
        OUTPUT("[LAN] Checkpoint local=%d all=%d players=%u\n",int(saved),int(all),Players());
        return all;
    }
}
