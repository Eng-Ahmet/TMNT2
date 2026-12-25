# Third-party dependencies

[Handbook](../../../../../../../.agent/skills/tmnt-maintenance/references/project/README.md) · [Related guide](../../../../../../../.agent/rules/windows.md)

`vendor`

## Responsibility

This tree holds external SDKs and libraries used by platform-specific targets. Their APIs and build settings affect both compilation and binary compatibility.

## Where to start

Read PlatformWin.cmake and PlatformWeb.cmake to determine which include paths and libraries a target actually uses. Keep application changes in the integration layer where possible.

## What to check

Check platform, architecture, toolchain and linked library versions. Rebuild a representative target before judging a dependency change.

<!-- DIRECTORY INDEX -->

[Parent chapter](../README.md) · [Source directory](../../../../../../../vendor)

## Inside this directory

- [Native middleware dependencies](cri/README.md) · `cri`
- [Graphics compatibility library](gl4es/README.md) · `gl4es`
- [RenderWare SDK integration](rwsdk37/README.md) · `rwsdk37`
- [SDL platform dependency](sdl3/README.md) · `sdl3`
