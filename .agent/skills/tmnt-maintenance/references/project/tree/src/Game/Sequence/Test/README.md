# Developer-only scene probes

[Handbook](../../../../../../../../../../.agent/skills/tmnt-maintenance/references/project/README.md) · [Related guide](../../../../../../../../../../.agent/rules/windows.md)

`src/Game/Sequence/Test`

## Responsibility

The test sequences isolate enemies, movies, pads, sound, unlocks and Enbu. Their availability depends on the build and process registration.

## Where to start

Find the test in DebugMainSequence or DebugMenuProcess, then inspect its specific Test sequence. Confirm which compilation flags enable it.

## What to check

Use disposable data for any state-changing check. Verify the same behavior through a normal game route before reporting a fix to a player-facing issue.

<!-- DIRECTORY INDEX -->

[Parent chapter](../README.md) · [Source directory](../../../../../../../../../../src/Game/Sequence/Test)

## File index

The links open source files. Symbols are a selection of names found in the file.

| File | Symbols, dimensions or size |
| --- | --- |
| [DbgUnlockProcess.cpp](../../../../../../../../../../src/Game/Sequence/Test/DbgUnlockProcess.cpp) | `CDbgUnlockProcess::Instance` · `CDbgUnlockProcess::Launch` · `CDbgUnlockProcess::Attach` |
| [DbgUnlockProcess.hpp](../../../../../../../../../../src/Game/Sequence/Test/DbgUnlockProcess.hpp) | `CDbgUnlockProcess` |
| [DebugMainSequence.cpp](../../../../../../../../../../src/Game/Sequence/Test/DebugMainSequence.cpp) | `CDebugMainSequence::Instance` · `CDebugMainSequence::~CDebugMainSequence` · `CDebugMainSequence::OnAttach` |
| [DebugMainSequence.hpp](../../../../../../../../../../src/Game/Sequence/Test/DebugMainSequence.hpp) | `CDebugMainSequence` |
| [DebugMenuProcess.cpp](../../../../../../../../../../src/Game/Sequence/Test/DebugMenuProcess.cpp) | `CDebugMenu::~CDebugMenu` · `CDebugMenu::PeriodSeq` · `CDebugMenu::PeriodMenu` |
| [DebugMenuProcess.hpp](../../../../../../../../../../src/Game/Sequence/Test/DebugMenuProcess.hpp) | `CDebugMenuCtrl` · `CDebugMenuProcess` |
| [DebugUtils.cpp](../../../../../../../../../../src/Game/Sequence/Test/DebugUtils.cpp) | `CDebugUtils::FormatThousands` · `CDebugUtils::FormatBytesSize` · `CDebugFontCtrl::~CDebugFontCtrl` |
| [DebugUtils.hpp](../../../../../../../../../../src/Game/Sequence/Test/DebugUtils.hpp) | `CDebugUtils` · `CDebugFontCtrl` · `CDebugMenuCtrl` |
| [EnbuTestSequence.cpp](../../../../../../../../../../src/Game/Sequence/Test/EnbuTestSequence.cpp) | `CEnbuTestSequence::Instance` · `CEnbuTestSequence::~CEnbuTestSequence` · `CEnbuTestSequence::OnAttach` |
| [EnbuTestSequence.hpp](../../../../../../../../../../src/Game/Sequence/Test/EnbuTestSequence.hpp) | `CEnbuTestSequence` · `MENU` |
| [EnemySelTestSequence.cpp](../../../../../../../../../../src/Game/Sequence/Test/EnemySelTestSequence.cpp) | `CEnemySelTestSequence::Instance` · `CEnemySelTestSequence::~CEnemySelTestSequence` · `CEnemySelTestSequence::OnAttach` |
| [EnemySelTestSequence.hpp](../../../../../../../../../../src/Game/Sequence/Test/EnemySelTestSequence.hpp) | `CEnemySelTestSequence` |
| [EnemyTestSequence.cpp](../../../../../../../../../../src/Game/Sequence/Test/EnemyTestSequence.cpp) | `CLoadEnemyTestSeqState::OnAttach` · `CPlayEnemyTestSeqState::OnAttach` · `CPlayEnemyTestSeqState::OnMove` |
| [EnemyTestSequence.hpp](../../../../../../../../../../src/Game/Sequence/Test/EnemyTestSequence.hpp) | `CLoadEnemyTestSeqState` · `CPlayEnemyTestSeqState` · `CEnemyTestSequence` |
| [TestMovieSequence.cpp](../../../../../../../../../../src/Game/Sequence/Test/TestMovieSequence.cpp) | `CTestMovieSequence::Instance` · `CTestMovieSequence::CTestMovieSequence` · `CTestMovieSequence::~CTestMovieSequence` |
| [TestMovieSequence.hpp](../../../../../../../../../../src/Game/Sequence/Test/TestMovieSequence.hpp) | `CTestMovieSequence` |
| [TestPadSequence.cpp](../../../../../../../../../../src/Game/Sequence/Test/TestPadSequence.cpp) | `CTestPadSequence::Instance` · `CTestPadSequence::~CTestPadSequence` · `CTestPadSequence::OnAttach` |
| [TestPadSequence.hpp](../../../../../../../../../../src/Game/Sequence/Test/TestPadSequence.hpp) | `CTestPadSequence` |
| [TestSoundSequence.cpp](../../../../../../../../../../src/Game/Sequence/Test/TestSoundSequence.cpp) | `CTestSoundSequence::~CTestSoundSequence` · `CTestSoundSequence::OnAttach` · `CTestSoundSequence::OnDetach` |
| [TestSoundSequence.hpp](../../../../../../../../../../src/Game/Sequence/Test/TestSoundSequence.hpp) | `CProcess` |
