# Sequence dispatch and messages

[Handbook](../../../../../../../../../../.agent/skills/tmnt-maintenance/references/project/README.md) · [Related guide](../../../../../../../../../../.agent/rules/game-architecture.md)

`src/System/Common/Process`

## Responsibility

ProcessDispatcher, ProcessMail and ProcessMemory support scheduling, transitions and per-process state. A sequence can start other processes and receive messages from them.

## Where to start

Find the process registration and state transition. Trace which process sends the message, which process consumes it and when its memory is released.

## What to check

Enter and leave a nested menu repeatedly. Check that the parent resumes once and that messages from the prior child cannot trigger a second transition.

<!-- DIRECTORY INDEX -->

[Parent chapter](../README.md) · [Source directory](../../../../../../../../../../src/System/Common/Process)

## File index

The links open source files. Symbols are a selection of names found in the file.

| File | Symbols, dimensions or size |
| --- | --- |
| [Process.cpp](../../../../../../../../../../src/System/Common/Process/Process.cpp) | `CResources::~CResources` · `CResources::Attach` · `CResources::Mail` |
| [Process.hpp](../../../../../../../../../../src/System/Common/Process/Process.hpp) | `CProcessDispatcher` · `CProcessMail` · `CProcessMemory` |
| [ProcessDispatcher.cpp](../../../../../../../../../../src/System/Common/Process/ProcessDispatcher.cpp) | `CAccesser::~CAccesser` · `CAccesser::Insert` · `CAccesser::Erase` |
| [ProcessDispatcher.hpp](../../../../../../../../../../src/System/Common/Process/ProcessDispatcher.hpp) | `CProcessMemory` · `CProcessMail` · `CProcessDispatcher` |
| [ProcessInfo.cpp](../../../../../../../../../../src/System/Common/Process/ProcessInfo.cpp) | `CProcessInfo::~CProcessInfo` · `CProcessInfo::Set` · `CProcessInfo::Process` |
| [ProcessInfo.hpp](../../../../../../../../../../src/System/Common/Process/ProcessInfo.hpp) | `CProcessDispatcher` · `CProcess` · `CProcessInfo` |
| [ProcessMail.cpp](../../../../../../../../../../src/System/Common/Process/ProcessMail.cpp) | `CMailBox::~CMailBox` · `CMailBox::Clear` · `CMailBox::Accept` |
| [ProcessMail.hpp](../../../../../../../../../../src/System/Common/Process/ProcessMail.hpp) | `CProcessMail` · `CMailBox` |
| [ProcessMemory.cpp](../../../../../../../../../../src/System/Common/Process/ProcessMemory.cpp) | `CProcessMemory::CProcessMemory` · `CProcessMemory::Alloc` · `CProcessMemory::Free` |
| [ProcessMemory.hpp](../../../../../../../../../../src/System/Common/Process/ProcessMemory.hpp) | `CProcessMemory` |
| [ProcessTypes.hpp](../../../../../../../../../../src/System/Common/Process/ProcessTypes.hpp) | `CProcess` · `PROCESSTYPES` · `PROCESS` |
| [Sequence.cpp](../../../../../../../../../../src/System/Common/Process/Sequence.cpp) | `CSequence::GetCurrently` · `CSequence::~CSequence` · `CSequence::Attach` |
| [Sequence.hpp](../../../../../../../../../../src/System/Common/Process/Sequence.hpp) | `CSequence` · `CPrivate` |
