# Reusable character attachments

[Handbook](../../../../../../../../../../.agent/skills/tmnt-maintenance/references/project/README.md) · [Related guide](../../../../../../../../../../.agent/rules/characters.md)

`src/Game/Component/Module`

## Responsibility

Modules implement per-character features such as light, shadows, footprints, trails, bandanas, blink and voice changes. Each one needs a compatible host model.

## Where to start

Use ModuleManager and ModuleType to find registration. Inspect the concrete player or enemy that attaches the module and which bone or state it reads.

## What to check

Switch between a turtle and a borrowed boss. Verify that only the matching trails, sounds and effects remain after switching and after a hit.

<!-- DIRECTORY INDEX -->

[Parent chapter](../README.md) · [Source directory](../../../../../../../../../../src/Game/Component/Module)

## File index

The links open source files. Symbols are a selection of names found in the file.

| File | Symbols, dimensions or size |
| --- | --- |
| [AccumulateModule.cpp](../../../../../../../../../../src/Game/Component/Module/AccumulateModule.cpp) | `CAccumulateUnit::~CAccumulateUnit` · `CAccumulateUnit::Run` · `CAccumulateUnit::Draw` |
| [AccumulateModule.hpp](../../../../../../../../../../src/Game/Component/Module/AccumulateModule.hpp) | `CModel` · `CAccumulate` · `CCharacter` |
| [AmbientLightModule.cpp](../../../../../../../../../../src/Game/Component/Module/AmbientLightModule.cpp) | `CAmbientLightModule::Run` |
| [AmbientLightModule.hpp](../../../../../../../../../../src/Game/Component/Module/AmbientLightModule.hpp) | `CCharacter` · `CAmbientLightModule` |
| [AtomicDisplayControlModule.cpp](../../../../../../../../../../src/Game/Component/Module/AtomicDisplayControlModule.cpp) | `CAtomicDisplayControlModule::~CAtomicDisplayControlModule` · `CAtomicDisplayControlModule::Run` · `CAtomicDisplayControlModule::Draw` |
| [AtomicDisplayControlModule.hpp](../../../../../../../../../../src/Game/Component/Module/AtomicDisplayControlModule.hpp) | `CCharacter` · `CModel` · `CAtomicDisplayControlModule` |
| [BandanaModule.cpp](../../../../../../../../../../src/Game/Component/Module/BandanaModule.cpp) | `CBandanaModule::~CBandanaModule` · `CBandanaModule::Run` · `std::isfinite` |
| [BandanaModule.hpp](../../../../../../../../../../src/Game/Component/Module/BandanaModule.hpp) | `CCloth` · `CModel` · `CCharacter` |
| [BarrierModule.cpp](../../../../../../../../../../src/Game/Component/Module/BarrierModule.cpp) | `CBarrierModule::DrawAll` · `CBarrierModule::~CBarrierModule` · `CBarrierModule::Run` |
| [BarrierModule.hpp](../../../../../../../../../../src/Game/Component/Module/BarrierModule.hpp) | `CSphere` · `CTracer` · `CGameObject` |
| [BlinkCharacterModule.cpp](../../../../../../../../../../src/Game/Component/Module/BlinkCharacterModule.cpp) | `CBlinkCharacterModule::~CBlinkCharacterModule` · `CBlinkCharacterModule::Run` · `CBlinkCharacterModule::Draw` |
| [BlinkCharacterModule.hpp](../../../../../../../../../../src/Game/Component/Module/BlinkCharacterModule.hpp) | `CPlayerCharacter` · `CModel` · `CBlinkCharacterModule` |
| [CharacterEffectModule.cpp](../../../../../../../../../../src/Game/Component/Module/CharacterEffectModule.cpp) | `CCharacterEffectModule::~CCharacterEffectModule` · `CCharacterEffectModule::Run` · `CCharacterEffectModule::Draw` |
| [CharacterEffectModule.hpp](../../../../../../../../../../src/Game/Component/Module/CharacterEffectModule.hpp) | `IModule` · `CCharacter` · `CharacterItemEffectModule` |
| [CircleShadowModule.cpp](../../../../../../../../../../src/Game/Component/Module/CircleShadowModule.cpp) | `CCircleShadowModule::New` · `CCircleShadowModule::DrawAll` · `CCircleShadowModule::~CCircleShadowModule` |
| [CircleShadowModule.hpp](../../../../../../../../../../src/Game/Component/Module/CircleShadowModule.hpp) | `CGameObject` · `CCircleShadowModule` |
| [DamageFloorModule.cpp](../../../../../../../../../../src/Game/Component/Module/DamageFloorModule.cpp) | `CGameProperty::GetTotalElapsedTime` · `CDamageFloorModule::~CDamageFloorModule` · `CDamageFloorModule::Run` |
| [DamageFloorModule.hpp](../../../../../../../../../../src/Game/Component/Module/DamageFloorModule.hpp) | `CCharacter` · `CDamageFloorModule` |
| [FootfallModule.cpp](../../../../../../../../../../src/Game/Component/Module/FootfallModule.cpp) | `CFootfallModule::~CFootfallModule` · `CFootfallModule::Run` · `CFootfallModule::Draw` |
| [FootfallModule.hpp](../../../../../../../../../../src/Game/Component/Module/FootfallModule.hpp) | `CCharacter` · `CPlayerCharacter` · `CFootfallModule` |
| [FootprintsModule.cpp](../../../../../../../../../../src/Game/Component/Module/FootprintsModule.cpp) | `CFootprintsModule::New` · `WORK::Clear` · `CFootprintsModule::~CFootprintsModule` |
| [FootprintsModule.hpp](../../../../../../../../../../src/Game/Component/Module/FootprintsModule.hpp) | `CPlayerCharacter` · `CFootprintsModule` · `FOOTTYPE` |
| [InkThicknessCtrlModule.cpp](../../../../../../../../../../src/Game/Component/Module/InkThicknessCtrlModule.cpp) | `CInkThicknessCtrlModule::Run` |
| [InkThicknessCtrlModule.hpp](../../../../../../../../../../src/Game/Component/Module/InkThicknessCtrlModule.hpp) | `CCharacter` · `CInkThicknessCtrlModule` |
| [LocusModule.cpp](../../../../../../../../../../src/Game/Component/Module/LocusModule.cpp) | `CLocusModule::~CLocusModule` · `CLocusModule::Run` · `CLocusModule::Draw` |
| [LocusModule.hpp](../../../../../../../../../../src/Game/Component/Module/LocusModule.hpp) | `CModel` · `CLocus` · `CCharacter` |
| [Module.cpp](../../../../../../../../../../src/Game/Component/Module/Module.cpp) | `IModule::~IModule` · `IModule::GetType` |
| [Module.hpp](../../../../../../../../../../src/Game/Component/Module/Module.hpp) | `IModule` |
| [ModuleDebug.cpp](../../../../../../../../../../src/Game/Component/Module/ModuleDebug.cpp) | 133 bytes |
| [ModuleDebug.hpp](../../../../../../../../../../src/Game/Component/Module/ModuleDebug.hpp) | `CModuleDebug` |
| [ModuleManager.cpp](../../../../../../../../../../src/Game/Component/Module/ModuleManager.cpp) | `CModuleManager::~CModuleManager` · `CModuleManager::Run` · `CModuleManager::Draw` |
| [ModuleManager.hpp](../../../../../../../../../../src/Game/Component/Module/ModuleManager.hpp) | `IModule` · `CModuleManager` |
| [ModuleType.hpp](../../../../../../../../../../src/Game/Component/Module/ModuleType.hpp) | `MODULETYPE` · `VALUE` |
| [PlayerAttributeControlModule.cpp](../../../../../../../../../../src/Game/Component/Module/PlayerAttributeControlModule.cpp) | `CPlayerAttributeControlModule::Run` · `CPlayerAttributeControlModule::Enable` · `CPlayerAttributeControlModule::Disable` |
| [PlayerAttributeControlModule.hpp](../../../../../../../../../../src/Game/Component/Module/PlayerAttributeControlModule.hpp) | `CPlayerCharacter` · `CPlayerAttributeControlModule` · `CConfusionAttributeControlModule` |
| [PlayerChangeVoiceModule.cpp](../../../../../../../../../../src/Game/Component/Module/PlayerChangeVoiceModule.cpp) | `CPlayerChangeVoiceModule::~CPlayerChangeVoiceModule` · `CPlayerChangeVoiceModule::Run` · `CPlayerChangeVoiceModule::Draw` |
| [PlayerChangeVoiceModule.hpp](../../../../../../../../../../src/Game/Component/Module/PlayerChangeVoiceModule.hpp) | `CPlayerCharacter` · `CPlayerChangeVoiceModule` |
| [RideCharacterEffectModule.cpp](../../../../../../../../../../src/Game/Component/Module/RideCharacterEffectModule.cpp) | `CRideEffectUnit::~CRideEffectUnit` · `CRideEffectUnit::Run` · `CRideEffectUnit::Initialize` |
| [RideCharacterEffectModule.hpp](../../../../../../../../../../src/Game/Component/Module/RideCharacterEffectModule.hpp) | `CPlayerCharacter` · `CRideEffectUnit` · `CRideCharacterEffectModule` |
| [RippleEffectModule.cpp](../../../../../../../../../../src/Game/Component/Module/RippleEffectModule.cpp) | `CRippleEffectModule::~CRippleEffectModule` · `CRippleEffectModule::Run` · `EFFECT_GENERIC::IsNeedWaterEffect` |
| [RippleEffectModule.hpp](../../../../../../../../../../src/Game/Component/Module/RippleEffectModule.hpp) | `CCharacter` · `CRippleEffectModule` · `RIPPLE_EFFECT_INFO` |
| [ToGimmickMessageModule.cpp](../../../../../../../../../../src/Game/Component/Module/ToGimmickMessageModule.cpp) | `CToGimmickMessageModule::New` · `CToGimmickMessageModule::~CToGimmickMessageModule` · `CToGimmickMessageModule::Run` |
| [ToGimmickMessageModule.hpp](../../../../../../../../../../src/Game/Component/Module/ToGimmickMessageModule.hpp) | `CPlayerCharacter` · `CToGimmickMessageModule` · `CDefaultCharacterToGimmickMessageModule` |
| [WallJumpSignModule.cpp](../../../../../../../../../../src/Game/Component/Module/WallJumpSignModule.cpp) | `CWallJumpSignModule::~CWallJumpSignModule` · `CWallJumpSignModule::Run` · `CWallJumpSignModule::Draw` |
| [WallJumpSignModule.hpp](../../../../../../../../../../src/Game/Component/Module/WallJumpSignModule.hpp) | `CPlayerCharacter` · `CWallJumpSignModule` |
