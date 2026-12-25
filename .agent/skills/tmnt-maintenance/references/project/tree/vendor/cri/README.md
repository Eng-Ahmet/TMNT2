# Native middleware dependencies

[Handbook](../../../../../../../../.agent/skills/tmnt-maintenance/references/project/README.md) · [Related guide](../../../../../../../../.agent/rules/web-cri.md)

`vendor/cri`

## Responsibility

These dependencies support the native archive and media interfaces. The web implementation exposes a narrower filesystem interface.

## Where to start

Trace a native file request from the common file manager to the PC backend before inspecting the SDK interface. Check version and architecture against the build inputs.

## What to check

Test archive reads, missing optional media and shutdown on Windows. Verify the browser port separately with its supported API surface.

<!-- DIRECTORY INDEX -->

[Parent chapter](../README.md) · [Source directory](../../../../../../../../vendor/cri)

## File index

The links open source files. Symbols are a selection of names found in the file.

| File | Symbols, dimensions or size |
| --- | --- |
| [include/adx_dsound8.h](../../../../../../../../vendor/cri/include/adx_dsound8.h) | 7,846 bytes |
| [include/adx_pc.h](../../../../../../../../vendor/cri/include/adx_pc.h) | 11,923 bytes |
| [include/adx_xaudio2.h](../../../../../../../../vendor/cri/include/adx_xaudio2.h) | 11,519 bytes |
| [include/cri_adxcs.h](../../../../../../../../vendor/cri/include/cri_adxcs.h) | 17,110 bytes |
| [include/cri_adxf.h](../../../../../../../../vendor/cri/include/cri_adxf.h) | 38,470 bytes |
| [include/cri_adxt.h](../../../../../../../../vendor/cri/include/cri_adxt.h) | 73,139 bytes |
| [include/cri_aixp.h](../../../../../../../../vendor/cri/include/cri_aixp.h) | 55,413 bytes |
| [include/cri_mw.h](../../../../../../../../vendor/cri/include/cri_mw.h) | 839 bytes |
| [include/cri_rofs.h](../../../../../../../../vendor/cri/include/cri_rofs.h) | 39,712 bytes |
| [include/cri_ut.h](../../../../../../../../vendor/cri/include/cri_ut.h) | 7,975 bytes |
| [include/cri_xpt.h](../../../../../../../../vendor/cri/include/cri_xpt.h) | 694 bytes |
| [include/cri_xpt_post.h](../../../../../../../../vendor/cri/include/cri_xpt_post.h) | 6,545 bytes |
| [include/cri_xpts_win.h](../../../../../../../../vendor/cri/include/cri_xpts_win.h) | 4,228 bytes |
| [include/crimwsfd.h](../../../../../../../../vendor/cri/include/crimwsfd.h) | 62,344 bytes |
| [include/crimwsfd_pc.h](../../../../../../../../vendor/cri/include/crimwsfd_pc.h) | 2,048 bytes |
| [include/sj.h](../../../../../../../../vendor/cri/include/sj.h) | 14,948 bytes |
| [lib/x64/cri_adxpcx64_dsound8.lib](../../../../../../../../vendor/cri/lib/x64/cri_adxpcx64_dsound8.lib) | 2,042,670 bytes |
| [lib/x64/cri_adxpcx64_xaudio2.lib](../../../../../../../../vendor/cri/lib/x64/cri_adxpcx64_xaudio2.lib) | 2,034,302 bytes |
| [lib/x64/cri_mwsfdpcx64.lib](../../../../../../../../vendor/cri/lib/x64/cri_mwsfdpcx64.lib) | 2,717,538 bytes |
| [lib/x86/cri_adxpcx86_dsound8.lib](../../../../../../../../vendor/cri/lib/x86/cri_adxpcx86_dsound8.lib) | 1,558,150 bytes |
| [lib/x86/cri_adxpcx86_xaudio2.lib](../../../../../../../../vendor/cri/lib/x86/cri_adxpcx86_xaudio2.lib) | 1,558,548 bytes |
| [lib/x86/cri_mwsfdpcx86.lib](../../../../../../../../vendor/cri/lib/x86/cri_mwsfdpcx86.lib) | 2,202,350 bytes |
