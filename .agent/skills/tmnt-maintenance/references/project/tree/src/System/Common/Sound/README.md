# Shared playback services

[Handbook](../../../../../../../../../../.agent/skills/tmnt-maintenance/references/project/README.md) · [Related guide](../../../../../../../../../../.agent/rules/game-architecture.md)

`src/System/Common/Sound`

## Responsibility

The sound code coordinates bank tables, queues, callbacks, memory, sequences and streams. Backend implementations and operating-system tasks live in separate branches.

## Where to start

Trace an ID through SdTable and SdLoader into the appropriate player. For an absent optional stream, inspect the loader result before debugging the audio device.

## What to check

Start with required data only. Compare a short effect with a longer stream and confirm that releasing the scene leaves the next playback request usable.

<!-- DIRECTORY INDEX -->

[Parent chapter](../README.md) · [Source directory](../../../../../../../../../../src/System/Common/Sound)

## Inside this directory

- [Playback backend selection](Backend/README.md) · `Backend`
- [Scheduling and timer adapters](Os/README.md) · `Os`

## File index

The links open source files. Symbols are a selection of names found in the file.

| File | Symbols, dimensions or size |
| --- | --- |
| [SdCallback.cpp](../../../../../../../../../../src/System/Common/Sound/SdCallback.cpp) | `CGameData::PlayParam` |
| [SdCallback.hpp](../../../../../../../../../../src/System/Common/Sound/SdCallback.hpp) | 1,007 bytes |
| [SdDrv.cpp](../../../../../../../../../../src/System/Common/Sound/SdDrv.cpp) | 34,174 bytes |
| [SdDrv.hpp](../../../../../../../../../../src/System/Common/Sound/SdDrv.hpp) | 1,868 bytes |
| [SdDrvCtrl.cpp](../../../../../../../../../../src/System/Common/Sound/SdDrvCtrl.cpp) | 8,468 bytes |
| [SdDrvCtrl.hpp](../../../../../../../../../../src/System/Common/Sound/SdDrvCtrl.hpp) | 2,391 bytes |
| [SdIOSet.cpp](../../../../../../../../../../src/System/Common/Sound/SdIOSet.cpp) | 5,581 bytes |
| [SdIOSet.hpp](../../../../../../../../../../src/System/Common/Sound/SdIOSet.hpp) | 509 bytes |
| [SdLoadTask.hpp](../../../../../../../../../../src/System/Common/Sound/SdLoadTask.hpp) | 510 bytes |
| [SdLoader.cpp](../../../../../../../../../../src/System/Common/Sound/SdLoader.cpp) | 26,236 bytes |
| [SdLoader.hpp](../../../../../../../../../../src/System/Common/Sound/SdLoader.hpp) | `SdTransCodeTable_t` · `SdSeCodeTable_t` · `SdEnvelopeTable_t` |
| [SdLog.cpp](../../../../../../../../../../src/System/Common/Sound/SdLog.cpp) | 2,633 bytes |
| [SdLog.hpp](../../../../../../../../../../src/System/Common/Sound/SdLog.hpp) | 884 bytes |
| [SdMem.cpp](../../../../../../../../../../src/System/Common/Sound/SdMem.cpp) | 429 bytes |
| [SdMem.hpp](../../../../../../../../../../src/System/Common/Sound/SdMem.hpp) | 135 bytes |
| [SdQueue.cpp](../../../../../../../../../../src/System/Common/Sound/SdQueue.cpp) | 2,377 bytes |
| [SdQueue.hpp](../../../../../../../../../../src/System/Common/Sound/SdQueue.hpp) | `SdQueue_t` |
| [SdSeq.cpp](../../../../../../../../../../src/System/Common/Sound/SdSeq.cpp) | 24,958 bytes |
| [SdSeq.hpp](../../../../../../../../../../src/System/Common/Sound/SdSeq.hpp) | `SdTempo_t` · `SdStep_t` · `SdVolume_t` |
| [SdSeqCtrl.cpp](../../../../../../../../../../src/System/Common/Sound/SdSeqCtrl.cpp) | 15,239 bytes |
| [SdSeqCtrl.hpp](../../../../../../../../../../src/System/Common/Sound/SdSeqCtrl.hpp) | 90 bytes |
| [SdSeqPlyTable.cpp](../../../../../../../../../../src/System/Common/Sound/SdSeqPlyTable.cpp) | 3,510 bytes |
| [SdSeqPlyTable.hpp](../../../../../../../../../../src/System/Common/Sound/SdSeqPlyTable.hpp) | 158 bytes |
| [SdStr.cpp](../../../../../../../../../../src/System/Common/Sound/SdStr.cpp) | 12,423 bytes |
| [SdStr.hpp](../../../../../../../../../../src/System/Common/Sound/SdStr.hpp) | `SdQueue_t` · `SdStrQueueData_t` · `SdStr_t` |
| [SdTable.cpp](../../../../../../../../../../src/System/Common/Sound/SdTable.cpp) | 19,241 bytes |
| [SdTable.hpp](../../../../../../../../../../src/System/Common/Sound/SdTable.hpp) | 289 bytes |
| [SdThread.hpp](../../../../../../../../../../src/System/Common/Sound/SdThread.hpp) | 400 bytes |
| [SdTimer.hpp](../../../../../../../../../../src/System/Common/Sound/SdTimer.hpp) | 106 bytes |
| [SdTypes.hpp](../../../../../../../../../../src/System/Common/Sound/SdTypes.hpp) | `SdSurCtrl_t` · `SdSetSoundCode_t` · `SdSetDriverCode_t` |
