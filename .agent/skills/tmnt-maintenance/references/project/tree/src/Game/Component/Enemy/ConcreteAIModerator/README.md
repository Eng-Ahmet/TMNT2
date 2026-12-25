# AI families and special cases

[Handbook](../../../../../../../../../../../.agent/skills/tmnt-maintenance/references/project/README.md) · [Related guide](../../../../../../../../../../../.agent/skills/tmnt-maintenance/references/STAGE_SPECIFIC_ENTITY_EXTRACTION.md)

`src/Game/Component/Enemy/ConcreteAIModerator`

## Responsibility

Some enemies share a base decision loop, while others have a numbered AI implementation. A change to a base family can reach several fighters.

## Where to start

Compare a numbered AI such as 075LeatherheadAI with its base class. Follow target choice and distance conditions into the selected order and action.

## What to check

Test near and distant targets, a blocked route and a target leaving range. For a stage-specific action, confirm that the required environment is available.

<!-- DIRECTORY INDEX -->

[Parent chapter](../README.md) · [Source directory](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteAIModerator)

## File index

The links open source files. Symbols are a selection of names found in the file.

| File | Symbols, dimensions or size |
| --- | --- |
| [001PurpleDragonGangAI.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteAIModerator/001PurpleDragonGangAI.cpp) | `C001PurpleDragonGangAI::Instance` · `C001PurpleDragonGangAI::~C001PurpleDragonGangAI` · `C001PurpleDragonGangAI::IsTakeThrowGrenade` |
| [001PurpleDragonGangAI.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteAIModerator/001PurpleDragonGangAI.hpp) | `C001PurpleDragonGangAI` |
| [030FootTechNinjaAI.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteAIModerator/030FootTechNinjaAI.cpp) | `CTransparent::~CTransparent` · `CTransparent::Run` · `CTransparent::SetState` |
| [030FootTechNinjaAI.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteAIModerator/030FootTechNinjaAI.hpp) | `C030FootTechNinjaAI` · `CTransparent` |
| [037TriceratonFlyingHarnessAI.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteAIModerator/037TriceratonFlyingHarnessAI.cpp) | `C037TriceratonFlyingHarnessAI::Instance` · `C037TriceratonFlyingHarnessAI::~C037TriceratonFlyingHarnessAI` · `C037TriceratonFlyingHarnessAI::IsTakeAttack` |
| [037TriceratonFlyingHarnessAI.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteAIModerator/037TriceratonFlyingHarnessAI.hpp) | `CPlayerCharacter` · `C037TriceratonFlyingHarnessAI` |
| [053BombBatMechAI.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteAIModerator/053BombBatMechAI.cpp) | `C053BombBatMechAI::Instance` · `C053BombBatMechAI::~C053BombBatMechAI` · `C053BombBatMechAI::IsTakeBodyBlow` |
| [053BombBatMechAI.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteAIModerator/053BombBatMechAI.hpp) | `C053BombBatMechAI` |
| [055KurageAI.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteAIModerator/055KurageAI.cpp) | `C055KurageAI::Instance` · `C055KurageAI::~C055KurageAI` · `C055KurageAI::OnSetActionOfRun` |
| [055KurageAI.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteAIModerator/055KurageAI.hpp) | `C055KurageAI` |
| [056KabutoAI.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteAIModerator/056KabutoAI.cpp) | `C056KabutoAI::Instance` · `C056KabutoAI::~C056KabutoAI` |
| [056KabutoAI.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteAIModerator/056KabutoAI.hpp) | `C056KabutoAI` |
| [057UtromSaucerAI.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteAIModerator/057UtromSaucerAI.cpp) | `C057UtromSaucerAI::Instance` |
| [057UtromSaucerAI.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteAIModerator/057UtromSaucerAI.hpp) | `CAIModerator` · `CEnemyCharacter` · `C057UtromSaucerAI` |
| [074TraximusAI.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteAIModerator/074TraximusAI.cpp) | `CActionTable::GetListNum` · `CActionTable::GetStateHandle` · `Utils6034::IActionDispatcher` |
| [074TraximusAI.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteAIModerator/074TraximusAI.hpp) | `C074TraximusAI` · `ORDERTYPE_MOVE` · `ORDERTYPE_ATTACK` |
| [075LeatherheadAI.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteAIModerator/075LeatherheadAI.cpp) | `CDecisionUnitAttackToAir::CheckTerm` · `CBaseAI6045::CDecisionUnitAttackNormal` · `C075LeatherheadAI::Instance` |
| [075LeatherheadAI.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteAIModerator/075LeatherheadAI.hpp) | `CBaseLeatherheadChr` · `LEATHERHEAD_AI` · `ORDERTYPE_MOVE` |
| [080UltimateNinjaAI.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteAIModerator/080UltimateNinjaAI.cpp) | `CActionTable::GetListNum` · `CActionTable::GetStateHandle` · `CMapInfo::GetMapID` |
| [080UltimateNinjaAI.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteAIModerator/080UltimateNinjaAI.hpp) | `C080UltimateNinjaAI` · `ORDERTYPE_MOVE` · `ORDERTYPE_ATTACK` |
| [082HunAI.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteAIModerator/082HunAI.cpp) | `C082HunAI::Instance` · `C082HunAI::~C082HunAI` |
| [082HunAI.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteAIModerator/082HunAI.hpp) | `HUN_AI_082` · `FREQUENCY_INDEX` · `C082HunAI` |
| [083HunAI.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteAIModerator/083HunAI.cpp) | `CBaseHunAI::CDecisionUnitAttackRevenge` · `C083HunAI::Instance` · `C083HunAI::~C083HunAI` |
| [083HunAI.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteAIModerator/083HunAI.hpp) | `HUN_AI_083` · `FREQUENCY_INDEX` · `C083HunAI` |
| [084KaraiAI.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteAIModerator/084KaraiAI.cpp) | `CDecisionUnitMoveEscape::ProcEscapeSetting` · `Math::Vec3_FEqual` · `CAIUtils::CheckStep` |
| [084KaraiAI.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteAIModerator/084KaraiAI.hpp) | `KARAI_AI` · `ORDERTYPE_MOVE` · `ORDERTYPE_ATTACK` |
| [085MiyamotoUsagiAI.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteAIModerator/085MiyamotoUsagiAI.cpp) | `C085MiyamotoUsagiAI::Instance` · `C085MiyamotoUsagiAI::~C085MiyamotoUsagiAI` |
| [085MiyamotoUsagiAI.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteAIModerator/085MiyamotoUsagiAI.hpp) | `USAGIAI` · `ORDERTYPE_ATTACK` · `FREQUENCY_INDEX` |
| [087SlashuurAI.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteAIModerator/087SlashuurAI.cpp) | `C087SlashuurAI::Instance` · `C087SlashuurAI::~C087SlashuurAI` · `C087SlashuurAI::GuardProc` |
| [087SlashuurAI.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteAIModerator/087SlashuurAI.hpp) | `C087SlashuurAI` · `ORDERTYPE` · `WAIT` |
| [088ShredderAI.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteAIModerator/088ShredderAI.cpp) | `CActionTable::GetListNum` · `CActionTable::GetStateHandle` · `Utils6034::IActionDispatcher` |
| [088ShredderAI.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteAIModerator/088ShredderAI.hpp) | `C088ShredderAI` · `ACTION_TYPE` · `ATTACK_STATE` |
| [089FeudalJapanShredderAI.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteAIModerator/089FeudalJapanShredderAI.cpp) | `CActionTable::GetListNum` · `CActionTable::GetStateHandle` · `Utils6034::IActionDispatcher` |
| [089FeudalJapanShredderAI.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteAIModerator/089FeudalJapanShredderAI.hpp) | `C089FeudalJapanShredderAI` · `ORDERTYPE_ATTACK` · `ACTION_TYPE` |
| [090UltimateShredderAI.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteAIModerator/090UltimateShredderAI.cpp) | `CActionTable::GetListNum` · `CActionTable::GetStateHandle` · `CActionDispatcher::~CActionDispatcher` |
| [090UltimateShredderAI.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteAIModerator/090UltimateShredderAI.hpp) | `C090UltimateShredderAI` · `ORDERTYPE_ATTACK` · `ACTION_TYPE` |
| [091DrakoAI.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteAIModerator/091DrakoAI.cpp) | `C091DrakoAI::Instance` · `C091DrakoAI::~C091DrakoAI` · `C091DrakoAI::GuardProc` |
| [091DrakoAI.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteAIModerator/091DrakoAI.hpp) | `C091DrakoAI` · `ORDERTYPE` · `WAIT` |
| [BaseAI6034.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteAIModerator/BaseAI6034.cpp) | `CSmallMemoryManager::~CSmallMemoryManager` · `CSmallMemoryManager::PushGlobal` · `CSmallMemoryManager::PopGlobal` |
| [BaseAI6034.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteAIModerator/BaseAI6034.hpp) | `CEnemyCharacter` · `CCharacterCompositor` · `CPlayerStateWatcher` |
| [BaseAI6045.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteAIModerator/BaseAI6045.cpp) | `CEnemyAIDecisionUnit::SetInitParam` · `CEnemyAIDecisionUnit::IsSatisfyFrequency` · `CEnemyAIDecisionUnit::IsSatisfyAngleCondition` |
| [BaseAI6045.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteAIModerator/BaseAI6045.hpp) | `BASEAI6045` · `FREQUENCY_MOVE_TYPE` · `FREQUENCY_TRIGGER_TYPE` |
| [BaseBatAI.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteAIModerator/BaseBatAI.cpp) | `CBaseBatAI::Instance` · `CBaseBatAI::~CBaseBatAI` · `Math::RandFloat` |
| [BaseBatAI.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteAIModerator/BaseBatAI.hpp) | `CBaseBatAI` |
| [BaseCarnivorousPlantAI.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteAIModerator/BaseCarnivorousPlantAI.cpp) | `CBaseAI6045::CDecisionUnitAttackNormal` · `CBaseCarnivorousPlantAI::Instance` · `CBaseCarnivorousPlantAI::~CBaseCarnivorousPlantAI` |
| [BaseCarnivorousPlantAI.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteAIModerator/BaseCarnivorousPlantAI.hpp) | `BASECARNIVOROUSPLANT_AI` · `ORDERTYPE_ATTACK` · `AIDECISIONUNITNAME` |
| [BaseEliteAI.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteAIModerator/BaseEliteAI.cpp) | `CEliteAIParam::~CEliteAIParam` · `CEliteAIParam::Update` · `CEliteAIParam::DebugDrawPatrolAreaInfo` |
| [BaseEliteAI.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteAIModerator/BaseEliteAI.hpp) | `ELITEAI` · `PRIORITY` · `ORDERTYPE_WAIT` |
| [BaseEliteFootAI.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteAIModerator/BaseEliteFootAI.cpp) | `CBaseEliteFootAI::IsEliteCStage` · `CBaseEliteFootAI::IsAttackEnabled` · `CAIBehaviorAvoidAttack::Guard` |
| [BaseEliteFootAI.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteAIModerator/BaseEliteFootAI.hpp) | `ELITEFOOTAI` · `ORDERTYPE_MOVE` · `OREDERTYPE_ATTACk` |
| [BaseFlyingEnemyAI.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteAIModerator/BaseFlyingEnemyAI.cpp) | `CBaseFlyingEnemyAI::~CBaseFlyingEnemyAI` · `CBaseFlyingEnemyAI::IsHitWall` · `CBaseFlyingEnemyAI::SetCancelTimer` |
| [BaseFlyingEnemyAI.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteAIModerator/BaseFlyingEnemyAI.hpp) | `CBaseFlyingEnemyAI` · `STATE` |
| [BaseFootNinjaAI.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteAIModerator/BaseFootNinjaAI.cpp) | `CBaseFootNinjaAI::Instance` · `CBaseFootNinjaAI::~CBaseFootNinjaAI` · `CBaseFootNinjaAI::IsTakeBackAway` |
| [BaseFootNinjaAI.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteAIModerator/BaseFootNinjaAI.hpp) | `CBaseFootNinjaAI` |
| [BaseGeneralEnemyAI.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteAIModerator/BaseGeneralEnemyAI.cpp) | `CTarget::~CTarget` · `CTarget::Update` · `Math::FEqual` |
| [BaseGeneralEnemyAI.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteAIModerator/BaseGeneralEnemyAI.hpp) | `AIOT` · `TYPE` · `CTarget` |
| [BaseGrapplerAI.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteAIModerator/BaseGrapplerAI.cpp) | `CBaseGrapplerAI::Instance` · `CBaseGrapplerAI::~CBaseGrapplerAI` · `CBaseGrapplerAI::IsTakeAttack` |
| [BaseGrapplerAI.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteAIModerator/BaseGrapplerAI.hpp) | `CBaseGrapplerAI` |
| [BaseGunnerAI.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteAIModerator/BaseGunnerAI.cpp) | `CBaseGunnerAI::Instance` · `CBaseGunnerAI::~CBaseGunnerAI` · `Math::RandFloat` |
| [BaseGunnerAI.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteAIModerator/BaseGunnerAI.hpp) | `CBaseGunnerAI` |
| [BaseHunAI.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteAIModerator/BaseHunAI.cpp) | `CBaseAI6045::CDecisionUnitAttackNormal` · `CBaseAI6045::CDecisionUnitAttackCounter` · `CDecisionUnitAttackRevenge::SetAttackTypeNearRange` |
| [BaseHunAI.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteAIModerator/BaseHunAI.hpp) | `CBaseHunChr` · `BASEHUN_AI` · `ORDERTYPE_ATTACK` |
| [BaseKingNailAI.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteAIModerator/BaseKingNailAI.cpp) | `CBaseAI6045::CDecisionUnitAttackNormal` · `CBaseAI6045::CDecisionUnitAttackCounter` · `CBaseKingNailAI::Instance` |
| [BaseKingNailAI.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteAIModerator/BaseKingNailAI.hpp) | `BASEKINGNAIL_AI` · `ORDERTYPE_ATTACK` · `CATCHTRIGGER` |
| [BaseMouserAI.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteAIModerator/BaseMouserAI.cpp) | `CBaseAI6045::CDecisionUnitAttackNormal` · `CDecisionUnitAttackCommon::CheckObstacleFront` · `CAIUtils::CheckStep` |
| [BaseMouserAI.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteAIModerator/BaseMouserAI.hpp) | `BASEMOUSER_AI` · `ORDERTYPE_ATTACK` · `AIDECISIONUNITNAME` |
| [BaseNinjaRatsAI.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteAIModerator/BaseNinjaRatsAI.cpp) | `CBaseNinjaRatsAI::Instance` · `CBaseNinjaRatsAI::~CBaseNinjaRatsAI` · `CBaseNinjaRatsAI::ThinkStrategy` |
| [BaseNinjaRatsAI.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteAIModerator/BaseNinjaRatsAI.hpp) | `CBaseNinjaRatsAI` · `ORDERTYPE` · `WAIT` |
| [BaseRazorfistAI.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteAIModerator/BaseRazorfistAI.cpp) | `CBaseAI6045::CDecisionUnitAttackNormal` · `CBaseAI6045::CDecisionUnitAttackCounter` · `CDecisionUnitAttackCounter::ResetTarget` |
| [BaseRazorfistAI.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteAIModerator/BaseRazorfistAI.hpp) | `BASERAZORFIST_AI` · `ORDERTYPE_ATTACK` · `CATCHTRIGGER` |
| [BaseSpiderMonsterAI.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteAIModerator/BaseSpiderMonsterAI.cpp) | `CBaseAI6045::CDecisionUnitAttackNormal` · `CBaseAI6045::CDecisionUnitAttackCounter` · `CBaseSpiderMonsterAI::Instance` |
| [BaseSpiderMonsterAI.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteAIModerator/BaseSpiderMonsterAI.hpp) | `BASESPIDERMONSTER_AI` · `ORDERTYPE_ATTACK` · `CATCHTRIGGER` |
| [BaseSplinterAI.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteAIModerator/BaseSplinterAI.cpp) | `CBaseSplinterAI::Instance` · `CBaseSplinterAI::~CBaseSplinterAI` |
| [BaseSplinterAI.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteAIModerator/BaseSplinterAI.hpp) | `SPLINTERAI` · `ORDERTYPE_ATTACK` · `FREQUENCY_INDEX` |
| [BaseStoneBiterAI.cpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteAIModerator/BaseStoneBiterAI.cpp) | `CDecisionUnitBaseBiter::SetAttackOrder` · `CDecisionUnitBaseBiter::SetMoveOrder` · `CDecisionUnitBaseBiter::IsSatisfyFrequency` |
| [BaseStoneBiterAI.hpp](../../../../../../../../../../../src/Game/Component/Enemy/ConcreteAIModerator/BaseStoneBiterAI.hpp) | `BASESTONEBITER_AI` · `ORDERTYPE_MOVE` · `ORDERTYPE_ATTACK` |
