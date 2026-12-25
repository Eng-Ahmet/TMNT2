# Game state and results

[Handbook](../../../../../../../../../../.agent/skills/tmnt-maintenance/references/project/README.md) · [Related guide](../../../../../../../../../../.agent/skills/tmnt-maintenance/references/BOSS_UNLOCK_SYSTEM.md)

`src/Game/Component/GameData`

## Responsibility

GameData ties together progression, play parameters, results, options and records. Temporary play state and persisted records have different lifetimes.

## Where to start

Follow a cleared stage from GamePlayResult or RideCharaResult to the record that is updated. Identify the point where the game prepares data for saving.

## What to check

Use a disposable profile to compare fresh play, a completed stage and a subsequent load. Check practice activity leaves story progress unchanged.

<!-- DIRECTORY INDEX -->

[Parent chapter](../README.md) · [Source directory](../../../../../../../../../../src/Game/Component/GameData)

## Inside this directory

- [Display, input and sound preferences](Option/README.md) · `Option`
- [Persistent record families](Record/README.md) · `Record`

## File index

The links open source files. Symbols are a selection of names found in the file.

| File | Symbols, dimensions or size |
| --- | --- |
| [CharaResult.cpp](../../../../../../../../../../src/Game/Component/GameData/CharaResult.cpp) | `NODE::CompareEvaluation` · `NODE::Clear` · `NODE::AddTechnicalAction` |
| [CharaResult.hpp](../../../../../../../../../../src/Game/Component/GameData/CharaResult.hpp) | `CCharaResult` · `TECHINFO` · `TYPE` |
| [GameAttribute.cpp](../../../../../../../../../../src/Game/Component/GameData/GameAttribute.cpp) | `CGameAttribute::CGameAttribute` · `CGameAttribute::~CGameAttribute` · `CGameAttribute::Clear` |
| [GameAttribute.hpp](../../../../../../../../../../src/Game/Component/GameData/GameAttribute.hpp) | `CGameAttribute` |
| [GameData.cpp](../../../../../../../../../../src/Game/Component/GameData/GameData.cpp) | `CGameData::Initialize` · `CGameData::Terminate` · `CGameData::Load` |
| [GameData.hpp](../../../../../../../../../../src/Game/Component/GameData/GameData.hpp) | `TMNT2_SAVE_DATA` · `CGameData` |
| [GamePlayParam.cpp](../../../../../../../../../../src/Game/Component/GameData/GamePlayParam.cpp) | `CHARAINFO::Init` · `PLAYERCONTEXT::Init` · `PLAYERCONTEXT::AddChara` |
| [GamePlayParam.hpp](../../../../../../../../../../src/Game/Component/GameData/GamePlayParam.hpp) | `CGamePlayParam` · `AREAPLAYMODE` · `CHARAINFO` |
| [GamePlayResult.cpp](../../../../../../../../../../src/Game/Component/GameData/GamePlayResult.cpp) | `CGamePlayResult::EvaluateInt` · `CGamePlayResult::EvaluateFloat` · `CGamePlayResult::CGamePlayResult` |
| [GamePlayResult.hpp](../../../../../../../../../../src/Game/Component/GameData/GamePlayResult.hpp) | `CGamePlayResult` · `AREARESULT` · `CLEARSUB` |
| [GameRecord.cpp](../../../../../../../../../../src/Game/Component/GameData/GameRecord.cpp) | `CGameRecord::CGameRecord` · `CGameRecord::~CGameRecord` · `CGameRecord::Initialize` |
| [GameRecord.hpp](../../../../../../../../../../src/Game/Component/GameData/GameRecord.hpp) | `CGameRecord` · `RAWDATA` |
| [GameTime.cpp](../../../../../../../../../../src/Game/Component/GameData/GameTime.cpp) | `CGameTime::CGameTime` · `CGameTime::~CGameTime` · `CGameTime::Init` |
| [GameTime.hpp](../../../../../../../../../../src/Game/Component/GameData/GameTime.hpp) | `CGameTime` |
| [OptionData.cpp](../../../../../../../../../../src/Game/Component/GameData/OptionData.cpp) | `COptionData::~COptionData` · `COptionData::Initialize` · `COptionData::Terminate` |
| [OptionData.hpp](../../../../../../../../../../src/Game/Component/GameData/OptionData.hpp) | `COptionData` · `RAWDATA` |
| [RideCharaResult.cpp](../../../../../../../../../../src/Game/Component/GameData/RideCharaResult.cpp) | `NODE::CompareEvaluation` · `NODE::Clear` · `NODE::AddRideAction` |
| [RideCharaResult.hpp](../../../../../../../../../../src/Game/Component/GameData/RideCharaResult.hpp) | `CRideCharaResult` · `MODE` · `NODE` |
