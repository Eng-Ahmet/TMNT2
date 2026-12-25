# Results, celebrations and ending screens

[Handbook](../../../../../../../../../../.agent/skills/tmnt-maintenance/references/project/README.md) · [Related guide](../../../../../../../../../../.agent/skills/tmnt-maintenance/references/CHARACTER_ARTWORK_AND_ANIMATION_REPORT.md)

`src/Game/Sequence/Result`

## Responsibility

ResultSequence displays the outcome. EnbuSequence and EnbuProc handle the associated performance. Ending and staff roll sequences have separate transitions.

## Where to start

Trace the selected fighter and outcome to ResultFaceData, the Enbu load table and the next sequence. Check which path is intended for practice versus story.

## What to check

Observe a win, a loss and a skipped celebration. Confirm the correct character appears, inputs resume and practice returns without changing campaign records.

<!-- DIRECTORY INDEX -->

[Parent chapter](../README.md) · [Source directory](../../../../../../../../../../src/Game/Sequence/Result)

## File index

The links open source files. Symbols are a selection of names found in the file.

| File | Symbols, dimensions or size |
| --- | --- |
| [EnbuProc.cpp](../../../../../../../../../../src/Game/Sequence/Result/EnbuProc.cpp) | `CEnbuProc_Container::~CEnbuProc_Container` · `CEnbuProc_Container::Settings` · `std::strcmp` |
| [EnbuProc.hpp](../../../../../../../../../../src/Game/Sequence/Result/EnbuProc.hpp) | `CEnbuProc` |
| [EnbuSequence.cpp](../../../../../../../../../../src/Game/Sequence/Result/EnbuSequence.cpp) | `CEnbuSequence::Instance` · `CEnbuSequence::~CEnbuSequence` · `CEnbuSequence::OnAttach` |
| [EnbuSequence.hpp](../../../../../../../../../../src/Game/Sequence/Result/EnbuSequence.hpp) | `CCamera` · `CEnbuSequence` · `STEP` |
| [EndingSequence.cpp](../../../../../../../../../../src/Game/Sequence/Result/EndingSequence.cpp) | `CEndingSequence::Instance` · `CEndingSequence::~CEndingSequence` · `CEndingSequence::OnAttach` |
| [EndingSequence.hpp](../../../../../../../../../../src/Game/Sequence/Result/EndingSequence.hpp) | `CEndingSequence` · `STEP` |
| [ResultFaceData.hpp](../../../../../../../../../../src/Game/Sequence/Result/ResultFaceData.hpp) | 1,655,340 bytes |
| [ResultSequence.cpp](../../../../../../../../../../src/Game/Sequence/Result/ResultSequence.cpp) | `CResultWorkPool::~CResultWorkPool` · `CResultWorkPool::Draw` · `CResultWorkPool::TextureSetting` |
| [ResultSequence.hpp](../../../../../../../../../../src/Game/Sequence/Result/ResultSequence.hpp) | `CResultWorkPool` · `CResultSequence` |
| [StaffRollSequence.cpp](../../../../../../../../../../src/Game/Sequence/Result/StaffRollSequence.cpp) | `CStaffRoll::~CStaffRoll` · `CStaffRoll::Attach` · `CStaffRoll::Detach` |
| [StaffRollSequence.hpp](../../../../../../../../../../src/Game/Sequence/Result/StaffRollSequence.hpp) | `CStaffRollSequence` |
