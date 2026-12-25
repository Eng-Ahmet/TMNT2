# Normal stages and practice sessions

[Handbook](../../../../../../../../../../.agent/skills/tmnt-maintenance/references/project/README.md) · [Related guide](../../../../../../../../../../.agent/skills/tmnt-maintenance/references/TRAINING_ATTACK_RESULTS.md)

`src/Game/Sequence/Stage`

## Responsibility

StageBaseSequence and the normal stage states connect scene setup, play, pause and exit. TrainingStrikeQA records scripted actions in test sessions.

## Where to start

Trace NormalStageSequence and NormalStageSeqState for player creation, the chosen arena and the result route. Inspect replay switches only for a controlled reproduction.

## What to check

Start a normal stage, start practice on the same map and return to the menu. Compare camera, HUD, pause, final result and persisted progress.

<!-- DIRECTORY INDEX -->

[Parent chapter](../README.md) · [Source directory](../../../../../../../../../../src/Game/Sequence/Stage)

## File index

The links open source files. Symbols are a selection of names found in the file.

| File | Symbols, dimensions or size |
| --- | --- |
| [E3StageSequence.cpp](../../../../../../../../../../src/Game/Sequence/Stage/E3StageSequence.cpp) | 0 bytes |
| [E3StageSequence.hpp](../../../../../../../../../../src/Game/Sequence/Stage/E3StageSequence.hpp) | 0 bytes |
| [NormalStageSeqState.cpp](../../../../../../../../../../src/Game/Sequence/Stage/NormalStageSeqState.cpp) | `CLoadNormalStageSeqState::OnDetach` |
| [NormalStageSeqState.hpp](../../../../../../../../../../src/Game/Sequence/Stage/NormalStageSeqState.hpp) | `CLoadNormalStageSeqState` |
| [NormalStageSequence.cpp](../../../../../../../../../../src/Game/Sequence/Stage/NormalStageSequence.cpp) | `CNormalStageSequence::Instance` · `CNormalStageSequence::CNormalStageSequence` · `CNormalStageSequence::~CNormalStageSequence` |
| [NormalStageSequence.hpp](../../../../../../../../../../src/Game/Sequence/Stage/NormalStageSequence.hpp) | `CNormalStageSequence` |
| [PlayDemoSeqState.cpp](../../../../../../../../../../src/Game/Sequence/Stage/PlayDemoSeqState.cpp) | `CPlayDemoStageSeqState::OnAttach` · `CPlayDemoStageSeqState::OnDetach` · `CPlayDemoStageSeqState::OnMove` |
| [PlayDemoSeqState.hpp](../../../../../../../../../../src/Game/Sequence/Stage/PlayDemoSeqState.hpp) | `CPlayDemoStageSeqState` · `STEP` |
| [PlayDemoSequence.cpp](../../../../../../../../../../src/Game/Sequence/Stage/PlayDemoSequence.cpp) | `CPlayDemoSequence::Instance` · `CPlayDemoSequence::~CPlayDemoSequence` · `CPlayDemoSequence::OnAttach` |
| [PlayDemoSequence.hpp](../../../../../../../../../../src/Game/Sequence/Stage/PlayDemoSequence.hpp) | `CPlayDemoSequence` · `STAGEINFO` |
| [StageBaseSequence.cpp](../../../../../../../../../../src/Game/Sequence/Stage/StageBaseSequence.cpp) | `CStageBaseSequence::~CStageBaseSequence` · `CStageBaseSequence::OnAttach` · `CStageBaseSequence::OnDetach` |
| [StageBaseSequence.hpp](../../../../../../../../../../src/Game/Sequence/Stage/StageBaseSequence.hpp) | `IStageSeqState` · `CStageBaseSequence` · `STATE` |
| [StageSeqState.cpp](../../../../../../../../../../src/Game/Sequence/Stage/StageSeqState.cpp) | `CDummyStageState::Instance` · `CLoadStageSeqState::OnAttach` · `CLoadStageSeqState::OnDetach` |
| [StageSeqState.hpp](../../../../../../../../../../src/Game/Sequence/Stage/StageSeqState.hpp) | `CStageBaseSequence` · `IStageSeqState` · `CDummyStageState` |
| [TrainingStrikeQA.inl](../../../../../../../../../../src/Game/Sequence/Stage/TrainingStrikeQA.inl) | `Training` · `PLAYERTYPES` |
