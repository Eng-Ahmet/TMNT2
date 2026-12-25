# Combat and environmental effects

[Handbook](../../../../../../../../../../.agent/skills/tmnt-maintenance/references/project/README.md) · [Related guide](../../../../../../../../../../.agent/skills/tmnt-maintenance/references/combat-audit.md)

`src/Game/Component/Effect`

## Responsibility

Effects cover projectile visuals, flashes, weather, trails and other timed objects. Magic setup and effect lifetime have separate responsibilities.

## Where to start

Follow the action to MagicSetup and its ID, then inspect MagicManager or EffectManager and the associated texture dictionary. Check the owner and attachment point.

## What to check

Trigger the same move near and far away. Observe hit timing, effect position and cleanup after interruption or a stage exit.

<!-- DIRECTORY INDEX -->

[Parent chapter](../README.md) · [Source directory](../../../../../../../../../../src/Game/Component/Effect)

## File index

The links open source files. Symbols are a selection of names found in the file.

| File | Symbols, dimensions or size |
| --- | --- |
| [Accumulate.cpp](../../../../../../../../../../src/Game/Component/Effect/Accumulate.cpp) | `CAccumulate::~CAccumulate` · `CAccumulate::Draw` · `CAccumulate::SetModel` |
| [Accumulate.hpp](../../../../../../../../../../src/Game/Component/Effect/Accumulate.hpp) | `CModel` · `CAccumulate` |
| [Effect.cpp](../../../../../../../../../../src/Game/Component/Effect/Effect.cpp) | `CEffect::~CEffect` · `CEffect::Run` · `CEffect::Clone` |
| [Effect.hpp](../../../../../../../../../../src/Game/Component/Effect/Effect.hpp) | `CTracer` · `CParticleSet` · `CEffect` |
| [EffectGeneric.cpp](../../../../../../../../../../src/Game/Component/Effect/EffectGeneric.cpp) | 8,413 bytes |
| [EffectGeneric.hpp](../../../../../../../../../../src/Game/Component/Effect/EffectGeneric.hpp) | `CHitAttackData` · `EFFECT_GENERIC` · `DEATHTYPE` |
| [EffectID.cpp](../../../../../../../../../../src/Game/Component/Effect/EffectID.cpp) | 10,486 bytes |
| [EffectID.hpp](../../../../../../../../../../src/Game/Component/Effect/EffectID.hpp) | `EFFECTID` · `VALUE` |
| [EffectManager.cpp](../../../../../../../../../../src/Game/Component/Effect/EffectManager.cpp) | `CEffectList::~CEffectList` · `CEffectList::Cleanup` · `CEffectList::IsEnableRegist` |
| [EffectManager.hpp](../../../../../../../../../../src/Game/Component/Effect/EffectManager.hpp) | `CTracer` · `CEffect` · `CMagicParameter` |
| [IceBlock.cpp](../../../../../../../../../../src/Game/Component/Effect/IceBlock.cpp) | `CIceBlockList::~CIceBlockList` · `CIceBlockList::Run` · `CIceBlockList::Draw` |
| [IceBlock.hpp](../../../../../../../../../../src/Game/Component/Effect/IceBlock.hpp) | `CIceBlockManager` |
| [Light.cpp](../../../../../../../../../../src/Game/Component/Effect/Light.cpp) | `CEffectLight::~CEffectLight` · `CEffectLight::Run` · `CEffectLight::Draw` |
| [Light.hpp](../../../../../../../../../../src/Game/Component/Effect/Light.hpp) | `CEffectLightManager` |
| [Magic.cpp](../../../../../../../../../../src/Game/Component/Effect/Magic.cpp) | `CMagic::~CMagic` · `CMagic::Run` · `Training::Active` |
| [Magic.hpp](../../../../../../../../../../src/Game/Component/Effect/Magic.hpp) | `CTracer` · `CLocus` · `CMagicParameter` |
| [MagicGeneric.cpp](../../../../../../../../../../src/Game/Component/Effect/MagicGeneric.cpp) | 9,837 bytes |
| [MagicGeneric.hpp](../../../../../../../../../../src/Game/Component/Effect/MagicGeneric.hpp) | `CCharacter` · `MAGIC_GENERIC` · `STEP` |
| [MagicID.cpp](../../../../../../../../../../src/Game/Component/Effect/MagicID.cpp) | 3,091 bytes |
| [MagicID.hpp](../../../../../../../../../../src/Game/Component/Effect/MagicID.hpp) | `MAGICID` · `VALUE` |
| [MagicManager.cpp](../../../../../../../../../../src/Game/Component/Effect/MagicManager.cpp) | `CMagicList::~CMagicList` · `CMagicList::Cleanup` · `CMagicList::IsEnableRegist` |
| [MagicManager.hpp](../../../../../../../../../../src/Game/Component/Effect/MagicManager.hpp) | `CGameObject` · `CTracer` · `CMagic` |
| [MagicParameter.cpp](../../../../../../../../../../src/Game/Component/Effect/MagicParameter.cpp) | `CMagicParameter::~CMagicParameter` · `CMagicParameter::SetBaseEffectName` · `CMagicParameter::SetFeature` |
| [MagicParameter.hpp](../../../../../../../../../../src/Game/Component/Effect/MagicParameter.hpp) | `CMagic` · `CMagicParameter` |
| [MagicSetup.cpp](../../../../../../../../../../src/Game/Component/Effect/MagicSetup.cpp) | 45,374 bytes |
| [MagicSetup.hpp](../../../../../../../../../../src/Game/Component/Effect/MagicSetup.hpp) | `MAGIC_SETUP` |
| [MagicTypes.hpp](../../../../../../../../../../src/Game/Component/Effect/MagicTypes.hpp) | `MAGICTYPES` · `COLLISIONATTACK` · `COLLISIONBODY` |
| [ScreenEffectAccel.cpp](../../../../../../../../../../src/Game/Component/Effect/ScreenEffectAccel.cpp) | `CScrEffectAccel::~CScrEffectAccel` · `CScrEffectAccel::Run` · `CScrEffectAccel::Draw` |
| [ScreenEffectAccel.hpp](../../../../../../../../../../src/Game/Component/Effect/ScreenEffectAccel.hpp) | `CMapCamera` · `CScreenEffectAccel` |
| [ScreenEffectFlash.cpp](../../../../../../../../../../src/Game/Component/Effect/ScreenEffectFlash.cpp) | `CScrEffectFlash::~CScrEffectFlash` · `CScrEffectFlash::Run` · `CScrEffectFlash::Draw` |
| [ScreenEffectFlash.hpp](../../../../../../../../../../src/Game/Component/Effect/ScreenEffectFlash.hpp) | `CScreenEffectFlash` |
| [ScreenEffectRain.cpp](../../../../../../../../../../src/Game/Component/Effect/ScreenEffectRain.cpp) | `CScrEffectRain::~CScrEffectRain` · `CScrEffectRain::Run` · `CScrEffectRain::Draw` |
| [ScreenEffectRain.hpp](../../../../../../../../../../src/Game/Component/Effect/ScreenEffectRain.hpp) | `CScreenEffectRain` |
| [Snow.cpp](../../../../../../../../../../src/Game/Component/Effect/Snow.cpp) | `CSnow::~CSnow` · `CSnow::Run` · `CSnow::Draw` |
| [Snow.hpp](../../../../../../../../../../src/Game/Component/Effect/Snow.hpp) | `CMapCamera` · `CSnowManager` |
| [Tracer.hpp](../../../../../../../../../../src/Game/Component/Effect/Tracer.hpp) | `CTracer` |
| [WaterSplash.cpp](../../../../../../../../../../src/Game/Component/Effect/WaterSplash.cpp) | `CWaterSplash::~CWaterSplash` · `CWaterSplash::Run` · `CWaterSplash::Draw` |
| [WaterSplash.hpp](../../../../../../../../../../src/Game/Component/Effect/WaterSplash.hpp) | `CWaterSplashManager` |
