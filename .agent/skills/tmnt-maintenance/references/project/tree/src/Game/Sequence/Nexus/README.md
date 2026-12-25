# Tournament progression

[Handbook](../../../../../../../../../../.agent/skills/tmnt-maintenance/references/project/README.md) · [Related guide](../../../../../../../../../../.agent/skills/tmnt-maintenance/references/STAGE_SPECIFIC_ENTITY_EXTRACTION.md)

`src/Game/Sequence/Nexus`

## Responsibility

NexusMenuSequence, NexusStageSequence, NexusRetrySequence and the camera manage tournament flow. Multiple stage scripts can use the same arena geometry.

## Where to start

Follow the chosen tournament round into its script and stage state. Resolve ST60X variants in the stage table before selecting an asset package.

## What to check

Compare two rounds with the same arena preview and different opponents. Test defeat, retry and the recorded outcome after a win.

<!-- DIRECTORY INDEX -->

[Parent chapter](../README.md) · [Source directory](../../../../../../../../../../src/Game/Sequence/Nexus)

## File index

The links open source files. Symbols are a selection of names found in the file.

| File | Symbols, dimensions or size |
| --- | --- |
| [NexusCamera.cpp](../../../../../../../../../../src/Game/Sequence/Nexus/NexusCamera.cpp) | `CNexusEnemyIntroductionCamera::Update` |
| [NexusCamera.hpp](../../../../../../../../../../src/Game/Sequence/Nexus/NexusCamera.hpp) | `CNexusEnemyIntroductionCamera` |
| [NexusMenuSequence.cpp](../../../../../../../../../../src/Game/Sequence/Nexus/NexusMenuSequence.cpp) | `CNexusMenuSequence::Instance` · `CNexusMenuSequence::~CNexusMenuSequence` · `CNexusMenuSequence::OnAttach` |
| [NexusMenuSequence.hpp](../../../../../../../../../../src/Game/Sequence/Nexus/NexusMenuSequence.hpp) | `CDialog` · `CAreaWorkPool` · `CNexusMenuSequence` |
| [NexusRetrySequence.cpp](../../../../../../../../../../src/Game/Sequence/Nexus/NexusRetrySequence.cpp) | `CNexusRetrySequence::Instance` · `CNexusRetrySequence::~CNexusRetrySequence` · `CNexusRetrySequence::OnAttach` |
| [NexusRetrySequence.hpp](../../../../../../../../../../src/Game/Sequence/Nexus/NexusRetrySequence.hpp) | `CDialog` · `CNexusRetrySequence` · `STEP` |
| [NexusStageSeqState.cpp](../../../../../../../../../../src/Game/Sequence/Nexus/NexusStageSeqState.cpp) | `CPlayNexusStageSeqState::OnAttach` · `CPlayNexusStageSeqState::OnDetach` · `CPlayNexusStageSeqState::OnMove` |
| [NexusStageSeqState.hpp](../../../../../../../../../../src/Game/Sequence/Nexus/NexusStageSeqState.hpp) | `IGameStageCameraUpdater` · `CPlayNexusStageSeqState` · `STEP` |
| [NexusStageSequence.cpp](../../../../../../../../../../src/Game/Sequence/Nexus/NexusStageSequence.cpp) | `CNexusStageSequence::Instance` · `CNexusStageSequence::CNexusStageSequence` · `CNexusStageSequence::~CNexusStageSequence` |
| [NexusStageSequence.hpp](../../../../../../../../../../src/Game/Sequence/Nexus/NexusStageSequence.hpp) | `CNexusStageSequence` |
