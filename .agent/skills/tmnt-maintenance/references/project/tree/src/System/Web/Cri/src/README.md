# Web middleware implementation

[Handbook](../../../../../../../../../../../.agent/skills/tmnt-maintenance/references/project/README.md) · [Related guide](../../../../../../../../../../../.agent/rules/web-cri.md)

`src/System/Web/Cri/src`

## Responsibility

The implementation brings filesystem calls into the web environment. Some filenames correspond to interfaces retained for build compatibility.

## Where to start

Trace adxf and cvfs operations to the active web file provider. Read each return path before deciding an operation is implemented.

## What to check

Compare a requested byte range to the same bytes from a local source and test end-of-file behavior. Record any unimplemented path explicitly.

<!-- DIRECTORY INDEX -->

[Parent chapter](../README.md) · [Source directory](../../../../../../../../../../../src/System/Web/Cri/src)

## File index

The links open source files. Symbols are a selection of names found in the file.

| File | Symbols, dimensions or size |
| --- | --- |
| [adxcrs.c](../../../../../../../../../../../src/System/Web/Cri/src/adxcrs.c) | 1,086 bytes |
| [adxcrs.h](../../../../../../../../../../../src/System/Web/Cri/src/adxcrs.h) | 261 bytes |
| [adxf.c](../../../../../../../../../../../src/System/Web/Cri/src/adxf.c) | 29,657 bytes |
| [adxf.h](../../../../../../../../../../../src/System/Web/Cri/src/adxf.h) | 80 bytes |
| [adxm.c](../../../../../../../../../../../src/System/Web/Cri/src/adxm.c) | 301 bytes |
| [adxm.h](../../../../../../../../../../../src/System/Web/Cri/src/adxm.h) | 80 bytes |
| [adxpc.c](../../../../../../../../../../../src/System/Web/Cri/src/adxpc.c) | 1,356 bytes |
| [adxpc.h](../../../../../../../../../../../src/System/Web/Cri/src/adxpc.h) | 107 bytes |
| [adxt.c](../../../../../../../../../../../src/System/Web/Cri/src/adxt.c) | 703 bytes |
| [adxt.h](../../../../../../../../../../../src/System/Web/Cri/src/adxt.h) | 80 bytes |
| [crs.c](../../../../../../../../../../../src/System/Web/Cri/src/crs.c) | 1,143 bytes |
| [crs.h](../../../../../../../../../../../src/System/Web/Cri/src/crs.h) | 312 bytes |
| [cvfs.c](../../../../../../../../../../../src/System/Web/Cri/src/cvfs.c) | 12,992 bytes |
| [cvfs.h](../../../../../../../../../../../src/System/Web/Cri/src/cvfs.h) | 4,362 bytes |
| [err.c](../../../../../../../../../../../src/System/Web/Cri/src/err.c) | 418 bytes |
| [err.h](../../../../../../../../../../../src/System/Web/Cri/src/err.h) | 359 bytes |
| [mwsfd.c](../../../../../../../../../../../src/System/Web/Cri/src/mwsfd.c) | 1,337 bytes |
| [mwsfd.h](../../../../../../../../../../../src/System/Web/Cri/src/mwsfd.h) | 83 bytes |
| [rwci.c](../../../../../../../../../../../src/System/Web/Cri/src/rwci.c) | 15,720 bytes |
| [rwci.h](../../../../../../../../../../../src/System/Web/Cri/src/rwci.h) | 246 bytes |
| [ut.c](../../../../../../../../../../../src/System/Web/Cri/src/ut.c) | 601 bytes |
| [ut.h](../../../../../../../../../../../src/System/Web/Cri/src/ut.h) | 1,043 bytes |
