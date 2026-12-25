# During-play HUD

[Handbook](../../../../../../../../../../.agent/skills/tmnt-maintenance/references/project/README.md) · [Related guide](../../../../../../../../../../.agent/rules/items-hud.md)

`src/Game/Component/Gauge`

## Responsibility

GaugeManager coordinates player meters, information, status and result displays. A correct number can still appear wrong if the meter scaling or sprite rectangle is wrong.

## Where to start

Compare GaugeMeter and GaugeStatus with the relevant game state. Identify the active sprite dictionary before editing a texture.

## What to check

Check full, partial and empty health with multiple players. Compare the displayed number with actual gameplay values and inspect edge alignment.

<!-- DIRECTORY INDEX -->

[Parent chapter](../README.md) · [Source directory](../../../../../../../../../../src/Game/Component/Gauge)

## File index

The links open source files. Symbols are a selection of names found in the file.

| File | Symbols, dimensions or size |
| --- | --- |
| [GaugeInformation.cpp](../../../../../../../../../../src/Game/Component/Gauge/GaugeInformation.cpp) | `CGaugeInformation_Container::~CGaugeInformation_Container` · `CGaugeInformation_Container::DispInitSub` · `CGaugeInformation_Container::PausePeriodSub` |
| [GaugeInformation.hpp](../../../../../../../../../../src/Game/Component/Gauge/GaugeInformation.hpp) | `CGaugeInformation` · `PAUSESTATUS` |
| [GaugeManager.cpp](../../../../../../../../../../src/Game/Component/Gauge/GaugeManager.cpp) | `CGaugeManager::Initialize` · `CGameData::PlayParam` · `CGaugeManager::Terminate` |
| [GaugeManager.hpp](../../../../../../../../../../src/Game/Component/Gauge/GaugeManager.hpp) | `CGaugeManager` · `ALPHAMODE` |
| [GaugeMeter.cpp](../../../../../../../../../../src/Game/Component/Gauge/GaugeMeter.cpp) | `CGaugeMeter_Container::~CGaugeMeter_Container` · `CGaugeMeter_Container::Period` · `CGaugeMeter_Container::Draw` |
| [GaugeMeter.hpp](../../../../../../../../../../src/Game/Component/Gauge/GaugeMeter.hpp) | `CGaugeMeter` |
| [GaugeResult.cpp](../../../../../../../../../../src/Game/Component/Gauge/GaugeResult.cpp) | `CGaugeResult_Container::~CGaugeResult_Container` · `CGaugeResult_Container::Period` · `CGameData::Attribute` |
| [GaugeResult.hpp](../../../../../../../../../../src/Game/Component/Gauge/GaugeResult.hpp) | `CGaugeResult` · `RESULTREQ` |
| [GaugeStatus.cpp](../../../../../../../../../../src/Game/Component/Gauge/GaugeStatus.cpp) | `CGaugeStatus_Container::~CGaugeStatus_Container` · `CGaugeStatus_Container::Period` · `CGaugeStatus_Container::Draw` |
| [GaugeStatus.hpp](../../../../../../../../../../src/Game/Component/Gauge/GaugeStatus.hpp) | `CGaugeStatus` · `EX_GAUGE_TYPE` |
