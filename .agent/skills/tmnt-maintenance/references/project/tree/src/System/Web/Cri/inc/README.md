# Web middleware declarations

[Handbook](../../../../../../../../../../../.agent/skills/tmnt-maintenance/references/project/README.md) · [Related guide](../../../../../../../../../../../.agent/rules/web-cri.md)

`src/System/Web/Cri/inc`

## Responsibility

These headers provide middleware types and call signatures expected by the compiled browser code. Platform type definitions can affect buffer layout.

## Where to start

Compare declarations in cri_adxf and the relevant cri_xpt headers with the implementation and caller. Check conditional definitions for the browser target.

## What to check

Compile the affected files and inspect size and offset assumptions at the file boundary. A declaration alone does not demonstrate working playback.

<!-- DIRECTORY INDEX -->

[Parent chapter](../README.md) · [Source directory](../../../../../../../../../../../src/System/Web/Cri/inc)

## File index

The links open source files. Symbols are a selection of names found in the file.

| File | Symbols, dimensions or size |
| --- | --- |
| [adx_dsound8.h](../../../../../../../../../../../src/System/Web/Cri/inc/adx_dsound8.h) | 8,869 bytes |
| [adx_pc.h](../../../../../../../../../../../src/System/Web/Cri/inc/adx_pc.h) | 13,869 bytes |
| [cri_adxcs.h](../../../../../../../../../../../src/System/Web/Cri/inc/cri_adxcs.h) | 17,110 bytes |
| [cri_adxf.h](../../../../../../../../../../../src/System/Web/Cri/inc/cri_adxf.h) | 38,470 bytes |
| [cri_adxt.h](../../../../../../../../../../../src/System/Web/Cri/inc/cri_adxt.h) | 73,139 bytes |
| [cri_aixp.h](../../../../../../../../../../../src/System/Web/Cri/inc/cri_aixp.h) | 55,413 bytes |
| [cri_mw.h](../../../../../../../../../../../src/System/Web/Cri/inc/cri_mw.h) | 839 bytes |
| [cri_rofs.h](../../../../../../../../../../../src/System/Web/Cri/inc/cri_rofs.h) | 39,712 bytes |
| [cri_ut.h](../../../../../../../../../../../src/System/Web/Cri/inc/cri_ut.h) | 7,975 bytes |
| [cri_xpt.h](../../../../../../../../../../../src/System/Web/Cri/inc/cri_xpt.h) | 694 bytes |
| [cri_xpt_post.h](../../../../../../../../../../../src/System/Web/Cri/inc/cri_xpt_post.h) | 6,545 bytes |
| [cri_xpts_web.h](../../../../../../../../../../../src/System/Web/Cri/inc/cri_xpts_web.h) | 4,709 bytes |
| [cri_xpts_win.h](../../../../../../../../../../../src/System/Web/Cri/inc/cri_xpts_win.h) | 4,228 bytes |
| [crimwsfd.h](../../../../../../../../../../../src/System/Web/Cri/inc/crimwsfd.h) | 62,344 bytes |
| [crimwsfd_pc.h](../../../../../../../../../../../src/System/Web/Cri/inc/crimwsfd_pc.h) | 2,048 bytes |
| [sj.h](../../../../../../../../../../../src/System/Web/Cri/inc/sj.h) | 14,948 bytes |
