# Routing between scenes

[Handbook](../../../../../../../../../.agent/skills/tmnt-maintenance/references/project/README.md) · [Related guide](../../../../../../../../../.agent/rules/game-architecture.md)

`src/Game/Sequence`

## Responsibility

GameMainSequence drives the main flow. TrialGameMainSequence and MovieSequence handle alternate or intermediate screens. Individual routes live in the subdirectories.

## Where to start

Begin with the active sequence and its requested successor. Check how it handles cancellation and whether it waits for assets, input or a child process.

## What to check

Trace startup through character selection and into a scene. Leave through the normal exit and through cancel. Check the first responsive frame on return.

<!-- DIRECTORY INDEX -->

[Parent chapter](../README.md) · [Source directory](../../../../../../../../../src/Game/Sequence)

## Inside this directory

- [World selection and transitions](Area/README.md) · `Area`
- [Home screen and hub state](Home/README.md) · `Home`
- [Title, roster and profile screens](Menu/README.md) · `Menu`
- [Tournament progression](Nexus/README.md) · `Nexus`
- [Results, celebrations and ending screens](Result/README.md) · `Result`
- [Vehicle courses and coin races](Ride/README.md) · `Ride`
- [Save and load screen transitions](SaveLoad/README.md) · `SaveLoad`
- [Normal stages and practice sessions](Stage/README.md) · `Stage`
- [Developer-only scene probes](Test/README.md) · `Test`

## File index

The links open source files. Symbols are a selection of names found in the file.

| File | Symbols, dimensions or size |
| --- | --- |
| [GameMainSequence.cpp](../../../../../../../../../src/Game/Sequence/GameMainSequence.cpp) | `CGameMainSequence::Instance` · `CGameMainSequence::~CGameMainSequence` · `CGameMainSequence::OnAttach` |
| [GameMainSequence.hpp](../../../../../../../../../src/Game/Sequence/GameMainSequence.hpp) | `CGameMainSequence` · `STEP` |
| [MovieSequence.cpp](../../../../../../../../../src/Game/Sequence/MovieSequence.cpp) | `CMovieSequence::Instance` · `CMovieSequence::~CMovieSequence` · `CMovieSequence::OnAttach` |
| [MovieSequence.hpp](../../../../../../../../../src/Game/Sequence/MovieSequence.hpp) | `CMovie` · `CMovieSequence` |
| [TrialGameMainSequence.cpp](../../../../../../../../../src/Game/Sequence/TrialGameMainSequence.cpp) | `CTrialGameMainSequence::Instance` · `CTrialGameMainSequence::~CTrialGameMainSequence` · `CTrialGameMainSequence::OnAttach` |
| [TrialGameMainSequence.hpp](../../../../../../../../../src/Game/Sequence/TrialGameMainSequence.hpp) | `CTrialGameMainSequence` |
