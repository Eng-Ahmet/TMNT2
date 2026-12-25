# File queues, names and archive tables

[Handbook](../../../../../../../../../../.agent/skills/tmnt-maintenance/references/project/README.md) · [Related guide](../../../../../../../../../../.agent/rules/regions.md)

`src/System/Common/File`

## Responsibility

The common file layer resolves logical names into file requests. Region-specific filename tables and the ADX manager determine which resources are opened.

## Where to start

Match a requested filename to FnameTable_PC_NA, EU or TRIAL. Trace it through FileQueue and the platform manager, then inspect the archive and offset.

## What to check

Test one loose file and one embedded member. Verify a missing request terminates cleanly and does not prevent the next queued file from loading.

<!-- DIRECTORY INDEX -->

[Parent chapter](../README.md) · [Source directory](../../../../../../../../../../src/System/Common/File)

## File index

The links open source files. Symbols are a selection of names found in the file.

| File | Symbols, dimensions or size |
| --- | --- |
| [AdxFileData.cpp](../../../../../../../../../../src/System/Common/File/AdxFileData.cpp) | `CAdxFileAccess::IsExist` · `CAdxFileAccess::GetLastFilename` · `CAdxFileAccess::~CAdxFileAccess` |
| [AdxFileData.hpp](../../../../../../../../../../src/System/Common/File/AdxFileData.hpp) | `CAdxFileAccess` |
| [AdxFileManager.cpp](../../../../../../../../../../src/System/Common/File/AdxFileManager.cpp) | `CAdxFileManager::LoadPt` · `CAdxFileManager::~CAdxFileManager` · `CAdxFileManager::Start` |
| [AdxFileManager.hpp](../../../../../../../../../../src/System/Common/File/AdxFileManager.hpp) | `CAdxFileManager` |
| [File.cpp](../../../../../../../../../../src/System/Common/File/File.cpp) | `CBaseFile::Initialize` · `CBaseFile::Terminate` · `CBaseFile::LoadPartition` |
| [File.hpp](../../../../../../../../../../src/System/Common/File/File.hpp) | `CFileManager` · `CBaseFile` · `CIDFile` |
| [FileData.cpp](../../../../../../../../../../src/System/Common/File/FileData.cpp) | `CFileAccess::IsExist` · `CFileAccess::~CFileAccess` · `CFileAccess::Open` |
| [FileData.hpp](../../../../../../../../../../src/System/Common/File/FileData.hpp) | `FILE_STAT` · `CFileAccess` · `CFileInfo` |
| [FileManager.cpp](../../../../../../../../../../src/System/Common/File/FileManager.cpp) | `CFileManager::Instance` · `CFileManager::~CFileManager` · `CFileManager::Start` |
| [FileManager.hpp](../../../../../../../../../../src/System/Common/File/FileManager.hpp) | `CFileManager` · `STAT` · `READ_REQUEST` |
| [FileQueue.hpp](../../../../../../../../../../src/System/Common/File/FileQueue.hpp) | `CFileQueue` |
| [FileTypes.hpp](../../../../../../../../../../src/System/Common/File/FileTypes.hpp) | `FILETYPES` |
| [Filename.cpp](../../../../../../../../../../src/System/Common/File/Filename.cpp) | `CFilename::ID` · `std::strncmp` · `CFilename::FullName` |
| [Filename.hpp](../../../../../../../../../../src/System/Common/File/Filename.hpp) | `CFilename` |
| [FnamePreprocess.hpp](../../../../../../../../../../src/System/Common/File/FnamePreprocess.hpp) | 522 bytes |
| [FnameTable_PC_EU.hpp](../../../../../../../../../../src/System/Common/File/FnameTable_PC_EU.hpp) | `FILEID` |
| [FnameTable_PC_NA.hpp](../../../../../../../../../../src/System/Common/File/FnameTable_PC_NA.hpp) | `FILEID` |
| [FnameTable_PC_TRIAL.hpp](../../../../../../../../../../src/System/Common/File/FnameTable_PC_TRIAL.hpp) | `FILEID` |
| [RwFileSystem.cpp](../../../../../../../../../../src/System/Common/File/RwFileSystem.cpp) | `CRwFileSystem::rwFileSystemClose` · `CRwFileSystem::rwFileSystemGetDeviceName` · `CRwFileSystem::rwFileSystemGetFile` |
| [RwFileSystem.hpp](../../../../../../../../../../src/System/Common/File/RwFileSystem.hpp) | `CRwFileSystem` · `CRwFile` |
| [RwFileSystemManager.cpp](../../../../../../../../../../src/System/Common/File/RwFileSystemManager.cpp) | `CRwFileSystemManager::Initialize` · `CRwFileSystemManager::Terminate` |
| [RwFileSystemManager.hpp](../../../../../../../../../../src/System/Common/File/RwFileSystemManager.hpp) | `CRwFileSystem` · `CRwFileSystemManager` |
| [StdFile.cpp](../../../../../../../../../../src/System/Common/File/StdFile.cpp) | `CStdFile::exist` · `CStdFile::~CStdFile` · `CStdFile::open` |
| [StdFile.hpp](../../../../../../../../../../src/System/Common/File/StdFile.hpp) | `CStdFile` |
