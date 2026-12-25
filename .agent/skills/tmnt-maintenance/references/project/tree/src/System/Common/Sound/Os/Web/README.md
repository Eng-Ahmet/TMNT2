# Browser sound scheduling

[Handbook](../../../../../../../../../../../../.agent/skills/tmnt-maintenance/references/project/README.md) · [Related guide](../../../../../../../../../../../../.agent/rules/web.md)

`src/System/Common/Sound/Os/Web`

## Responsibility

The web adapter provides SdLoadTaskWeb, SdThreadWeb and SdTimerWeb for browser-side loading and time progression.

## Where to start

Inspect how the adapter advances tasks through the browser loop. Check the underlying file read before attributing a late sound to playback scheduling.

## What to check

Test a cold load, a second request from cache and a tab visibility change. Confirm the game loop stays responsive while requests are pending.

<!-- DIRECTORY INDEX -->

[Parent chapter](../README.md) · [Source directory](../../../../../../../../../../../../src/System/Common/Sound/Os/Web)

## File index

The links open source files. Symbols are a selection of names found in the file.

| File | Symbols, dimensions or size |
| --- | --- |
| [SdLoadTaskWeb.cpp](../../../../../../../../../../../../src/System/Common/Sound/Os/Web/SdLoadTaskWeb.cpp) | 3,700 bytes |
| [SdThreadWeb.cpp](../../../../../../../../../../../../src/System/Common/Sound/Os/Web/SdThreadWeb.cpp) | 629 bytes |
| [SdTimerWeb.cpp](../../../../../../../../../../../../src/System/Common/Sound/Os/Web/SdTimerWeb.cpp) | 228 bytes |
