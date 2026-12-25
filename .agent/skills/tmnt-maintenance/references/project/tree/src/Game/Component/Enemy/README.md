# Enemy actors and observers

[Handbook](../../../../../../../../../../.agent/skills/tmnt-maintenance/references/project/README.md) · [Related guide](../../../../../../../../../../.agent/skills/tmnt-maintenance/references/COMPLETE_ENTITY_REGISTRY.md)

`src/Game/Component/Enemy`

## Responsibility

EnemyCharacter handles actor behavior while AI moderators, think orders and watchers choose and observe actions. Multiple forms can share an AI family.

## Where to start

Look up the numeric EnemyID. Locate the concrete actor, its AI moderator and the stage parameters before changing a shared utility.

## What to check

Use one affected and one unaffected actor. Check detection, attack choice, hit recovery, defeat and behavior when the target disappears.

<!-- DIRECTORY INDEX -->

[Parent chapter](../README.md) · [Source directory](../../../../../../../../../../src/Game/Component/Enemy)

## Inside this directory

- [AI families and special cases](ConcreteAIModerator/README.md) · `ConcreteAIModerator`
- [Numbered enemy implementations](ConcreteEnemyCharacter/README.md) · `ConcreteEnemyCharacter`

## File index

The links open source files. Symbols are a selection of names found in the file.

| File | Symbols, dimensions or size |
| --- | --- |
| [AIFrequencyParam.cpp](../../../../../../../../../../src/Game/Component/Enemy/AIFrequencyParam.cpp) | `CAIFrequencyParam::~CAIFrequencyParam` · `CAIFrequencyParam::Initialize` · `CAIFrequencyParam::DrawFreqTable` |
| [AIFrequencyParam.hpp](../../../../../../../../../../src/Game/Component/Enemy/AIFrequencyParam.hpp) | `CAIFrequencyParam` |
| [AIModerator.cpp](../../../../../../../../../../src/Game/Component/Enemy/AIModerator.cpp) | `CAIModerator::~CAIModerator` · `CAIModerator::Draw` · `CAIModerator::ThinkOrder` |
| [AIModerator.hpp](../../../../../../../../../../src/Game/Component/Enemy/AIModerator.hpp) | `CEnemyCharacter` · `CAIModerator` |
| [AIThinkOrder.cpp](../../../../../../../../../../src/Game/Component/Enemy/AIThinkOrder.cpp) | `CAIThinkOrder::~CAIThinkOrder` · `CAIThinkOrder::GetOrder` · `CAIThinkOrder::GetAnswer` |
| [AIThinkOrder.hpp](../../../../../../../../../../src/Game/Component/Enemy/AIThinkOrder.hpp) | `CAIThinkOrder` · `RESULT` · `ORDER` |
| [AIUtils.cpp](../../../../../../../../../../src/Game/Component/Enemy/AIUtils.cpp) | `CAIUtils::GetPlayerNum` · `CAIUtils::GetActivePlayer` · `CAIUtils::GetPlayerStateFlag` |
| [AIUtils.hpp](../../../../../../../../../../src/Game/Component/Enemy/AIUtils.hpp) | `CPlayerCharacter` · `CEnemyCharacter` · `CCharacterCompositor` |
| [AllyMelee.hpp](../../../../../../../../../../src/Game/Component/Enemy/AllyMelee.hpp) | `AllyMelee` |
| [CharacterCompositor.cpp](../../../../../../../../../../src/Game/Component/Enemy/CharacterCompositor.cpp) | `CCharacterCompositor::~CCharacterCompositor` · `CCharacterCompositor::Run` · `CCharacterCompositor::GetAttackCharacterType` |
| [CharacterCompositor.hpp](../../../../../../../../../../src/Game/Component/Enemy/CharacterCompositor.hpp) | `CEnemyCharacter` · `CCharacterCompositor` |
| [CommonEnemyObserver.cpp](../../../../../../../../../../src/Game/Component/Enemy/CommonEnemyObserver.cpp) | `CMotionManagedStatusObserver::~CMotionManagedStatusObserver` · `CMotionManagedStatusObserver::MotionRegist` · `CMotionManagedStatusObserver::MotionUnregist` |
| [CommonEnemyObserver.hpp](../../../../../../../../../../src/Game/Component/Enemy/CommonEnemyObserver.hpp) | `CMotionManagedStatusObserver` · `CCommonEnemyObserver` · `CIdleStatus` |
| [Enemy.cpp](../../../../../../../../../../src/Game/Component/Enemy/Enemy.cpp) | `CEnemy::New` · `CEnemy::GetNeededEffect` · `CEnemy::GetNeededStage` |
| [Enemy.hpp](../../../../../../../../../../src/Game/Component/Enemy/Enemy.hpp) | `CEnemyCharacter` · `CEnemy` |
| [EnemyCharacter.cpp](../../../../../../../../../../src/Game/Component/Enemy/EnemyCharacter.cpp) | `CStatusSubject::~CStatusSubject` · `CStatusSubject::Attach` · `CStatusSubject::Detach` |
| [EnemyCharacter.hpp](../../../../../../../../../../src/Game/Component/Enemy/EnemyCharacter.hpp) | `CAIModerator` · `CHitCatchData` · `CHitAttackData` |
| [EnemyDebug.cpp](../../../../../../../../../../src/Game/Component/Enemy/EnemyDebug.cpp) | 358 bytes |
| [EnemyDebug.hpp](../../../../../../../../../../src/Game/Component/Enemy/EnemyDebug.hpp) | `CEnemyDebug` |
| [EnemyID.cpp](../../../../../../../../../../src/Game/Component/Enemy/EnemyID.cpp) | 11,035 bytes |
| [EnemyID.hpp](../../../../../../../../../../src/Game/Component/Enemy/EnemyID.hpp) | `ENEMYID` · `VALUE` |
| [EnemyParameter.cpp](../../../../../../../../../../src/Game/Component/Enemy/EnemyParameter.cpp) | `CEnemyParameter::Initialize` · `CEnemyParameter::Terminate` · `CEnemyParameter::Read` |
| [EnemyParameter.hpp](../../../../../../../../../../src/Game/Component/Enemy/EnemyParameter.hpp) | `CEnemyParameter` · `FREQUENCY_INDEX` |
| [EnemyTracer.cpp](../../../../../../../../../../src/Game/Component/Enemy/EnemyTracer.cpp) | `CEnemyTracer::~CEnemyTracer` · `CEnemyTracer::GetDirection` · `CEnemyTracer::GetPosition` |
| [EnemyTracer.hpp](../../../../../../../../../../src/Game/Component/Enemy/EnemyTracer.hpp) | `CEnemyCharacter` · `CCharacterCompositor` · `CEnemyTracer` |
| [EnemyTypes.hpp](../../../../../../../../../../src/Game/Component/Enemy/EnemyTypes.hpp) | `ENEMYTYPES` · `APPEARTYPE` · `MOTIONNAMES` |
| [EnemyUtils.cpp](../../../../../../../../../../src/Game/Component/Enemy/EnemyUtils.cpp) | `CModelColorControl::CalcColorChange` · `CModelColorControl::~CModelColorControl` · `CModelColorControl::Initialize` |
| [EnemyUtils.hpp](../../../../../../../../../../src/Game/Component/Enemy/EnemyUtils.hpp) | `CGameObject` · `CEnemyCharacter` · `CCharacterCompositor` |
| [EnemyWatcher.cpp](../../../../../../../../../../src/Game/Component/Enemy/EnemyWatcher.cpp) | `CEnemyContainer::Instance` · `CServeEnemy::~CServeEnemy` · `CServeEnemy::Set` |
| [EnemyWatcher.hpp](../../../../../../../../../../src/Game/Component/Enemy/EnemyWatcher.hpp) | `CEnemyCharacter` · `CEnemyContainer` · `CServeEnemy` |
| [PlayerWatcher.cpp](../../../../../../../../../../src/Game/Component/Enemy/PlayerWatcher.cpp) | `CPlayerStateWatcher::CPlayerStateWatcher` · `CPlayerStateWatcher::~CPlayerStateWatcher` · `CPlayerStateWatcher::Reset` |
| [PlayerWatcher.hpp](../../../../../../../../../../src/Game/Component/Enemy/PlayerWatcher.hpp) | `CEnemyCharacter` · `CCharacterCompositor` · `CPlayerStateWatcher` |
