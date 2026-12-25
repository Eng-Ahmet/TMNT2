# Windows sound scheduling

[Handbook](../../../../../../../../../../../../.agent/skills/tmnt-maintenance/references/project/README.md) · [Related guide](../../../../../../../../../../../../.agent/rules/windows.md)

`src/System/Common/Sound/Os/Win`

## Responsibility

The Windows adapter handles sound loading tasks, thread primitives and timers. It mediates between shared queues and native scheduling.

## Where to start

Trace job submission in SdLoadTaskWin and review SdThreadWin and SdTimerWin for wake-up and teardown behavior.

## What to check

Start playback, leave the scene while work is pending and close the test process. Check for a stalled thread or a callback after teardown.

<!-- DIRECTORY INDEX -->

[Parent chapter](../README.md) · [Source directory](../../../../../../../../../../../../src/System/Common/Sound/Os/Win)

## File index

The links open source files. Symbols are a selection of names found in the file.

| File | Symbols, dimensions or size |
| --- | --- |
| [SdIncWin.hpp](../../../../../../../../../../../../src/System/Common/Sound/Os/Win/SdIncWin.hpp) | 531 bytes |
| [SdLoadTaskWin.cpp](../../../../../../../../../../../../src/System/Common/Sound/Os/Win/SdLoadTaskWin.cpp) | 6,896 bytes |
| [SdThreadWin.cpp](../../../../../../../../../../../../src/System/Common/Sound/Os/Win/SdThreadWin.cpp) | 3,968 bytes |
| [SdTimerWin.cpp](../../../../../../../../../../../../src/System/Common/Sound/Os/Win/SdTimerWin.cpp) | 755 bytes |
