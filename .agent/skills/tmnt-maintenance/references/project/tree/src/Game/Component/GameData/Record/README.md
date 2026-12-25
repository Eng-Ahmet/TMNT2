# Persistent record families

[Handbook](../../../../../../../../../../../.agent/skills/tmnt-maintenance/references/project/README.md) · [Related guide](../../../../../../../../../../../.agent/skills/tmnt-maintenance/references/BOSS_UNLOCK_SYSTEM.md)

`src/Game/Component/GameData/Record`

## Responsibility

Area, antique, database, item, Nexus and secret records capture different categories of progress. An unlock can depend on an existing clear record.

## Where to start

Identify the record used by a particular menu or award. Follow the write on completion and the read after loading. Keep index bounds compatible with old saves.

## What to check

Check a profile immediately before and after a clear. Repeat the same event, then reload to verify the reward is stable and unrelated entries remain intact.

<!-- DIRECTORY INDEX -->

[Parent chapter](../README.md) · [Source directory](../../../../../../../../../../../src/Game/Component/GameData/Record)

## File index

The links open source files. Symbols are a selection of names found in the file.

| File | Symbols, dimensions or size |
| --- | --- |
| [AntiqueRecord.cpp](../../../../../../../../../../../src/Game/Component/GameData/Record/AntiqueRecord.cpp) | `CAntiqueRecord::CAntiqueRecord` · `CAntiqueRecord::~CAntiqueRecord` · `CAntiqueRecord::SetDefault` |
| [AntiqueRecord.hpp](../../../../../../../../../../../src/Game/Component/GameData/Record/AntiqueRecord.hpp) | `CTimeObj` · `CAntiqueRecord` · `SHOPSTATE` |
| [AreaRecord.cpp](../../../../../../../../../../../src/Game/Component/GameData/Record/AreaRecord.cpp) | `CAreaRecord::CAreaRecord` · `CAreaRecord::~CAreaRecord` · `CAreaRecord::SetDefault` |
| [AreaRecord.hpp](../../../../../../../../../../../src/Game/Component/GameData/Record/AreaRecord.hpp) | `CAreaRecord` · `STATE` · `CLEAR_ROOT` |
| [DatabaseRecord.cpp](../../../../../../../../../../../src/Game/Component/GameData/Record/DatabaseRecord.cpp) | `CDatabaseRecord::CDatabaseRecord` · `CDatabaseRecord::~CDatabaseRecord` · `CDatabaseRecord::SetDefault` |
| [DatabaseRecord.hpp](../../../../../../../../../../../src/Game/Component/GameData/Record/DatabaseRecord.hpp) | `CDatabaseRecord` · `STATE` · `DBSTATE` |
| [ItemRecord.cpp](../../../../../../../../../../../src/Game/Component/GameData/Record/ItemRecord.cpp) | `CItemRecord::CItemRecord` · `CItemRecord::~CItemRecord` · `CItemRecord::SetDefault` |
| [ItemRecord.hpp](../../../../../../../../../../../src/Game/Component/GameData/Record/ItemRecord.hpp) | `CItemRecord` · `RAWDATA` |
| [NexusRecord.cpp](../../../../../../../../../../../src/Game/Component/GameData/Record/NexusRecord.cpp) | `CNexusRecord::CNexusRecord` · `CNexusRecord::~CNexusRecord` · `CNexusRecord::SetDefault` |
| [NexusRecord.hpp](../../../../../../../../../../../src/Game/Component/GameData/Record/NexusRecord.hpp) | `CNexusRecord` · `NEXUSSTATE` · `STATE` |
| [SecretRecord.cpp](../../../../../../../../../../../src/Game/Component/GameData/Record/SecretRecord.cpp) | `CSecretRecord::CSecretRecord` · `CSecretRecord::~CSecretRecord` · `CSecretRecord::SetDefault` |
| [SecretRecord.hpp](../../../../../../../../../../../src/Game/Component/GameData/Record/SecretRecord.hpp) | `CSecretRecord` · `RAWDATA` · `FLAGTYPE` |
