# Platform and SDK selection

[Handbook](../../../../../../../.agent/skills/tmnt-maintenance/references/project/README.md) · [Related guide](../../../../../../../.agent/rules/windows.md)

`cmake`

## Responsibility

The root build selects a platform module and sets the C and C++ language levels. The Windows target needs 32-bit dependencies. The web target uses the Emscripten toolchain.

## Where to start

Read PlatformWin.cmake for native sources, resources and manifests. FindDXSDK.cmake handles SDK discovery. Inspect PlatformWeb.cmake for browser link and export options.

## What to check

Check the CMake cache source root, architecture, toolchain and region before reusing a build tree. Verify the executable path used by the batch launcher.

<!-- DIRECTORY INDEX -->

[Parent chapter](../README.md) · [Source directory](../../../../../../../cmake)

## File index

The links open source files. Symbols are a selection of names found in the file.

| File | Symbols, dimensions or size |
| --- | --- |
| [FindDXSDK.cmake](../../../../../../../cmake/FindDXSDK.cmake) | 1,649 bytes |
| [Macro.cmake](../../../../../../../cmake/Macro.cmake) | 725 bytes |
| [PlatformWeb.cmake](../../../../../../../cmake/PlatformWeb.cmake) | 7,694 bytes |
| [PlatformWin.cmake](../../../../../../../cmake/PlatformWin.cmake) | 3,505 bytes |
