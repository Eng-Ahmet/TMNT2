# Graphics compatibility library

[Handbook](../../../../../../../../.agent/skills/tmnt-maintenance/references/project/README.md) · [Related guide](../../../../../../../../.agent/rules/web.md)

`vendor/gl4es`

## Responsibility

The compatibility library is part of the browser graphics dependency tree. Investigate platform selection before treating a rendering defect as shared game logic.

## Where to start

Trace the browser graphics device through its CMake include and link settings. Compare the render state on a working native scene.

## What to check

Check shader initialization, texture transparency, viewport dimensions and a resize. Record browser and graphics context details for any difference.

<!-- DIRECTORY INDEX -->

[Parent chapter](../README.md) · [Source directory](../../../../../../../../vendor/gl4es)

## File index

The links open source files. Symbols are a selection of names found in the file.

| File | Symbols, dimensions or size |
| --- | --- |
| [web/include/EGL/egl.h](../../../../../../../../vendor/gl4es/web/include/EGL/egl.h) | 20,706 bytes |
| [web/include/EGL/eglext.h](../../../../../../../../vendor/gl4es/web/include/EGL/eglext.h) | 67,227 bytes |
| [web/include/EGL/eglplatform.h](../../../../../../../../vendor/gl4es/web/include/EGL/eglplatform.h) | 6,489 bytes |
| [web/include/GL/gl.h](../../../../../../../../vendor/gl4es/web/include/GL/gl.h) | 87,078 bytes |
| [web/include/GL/gl_mangle.h](../../../../../../../../vendor/gl4es/web/include/GL/gl_mangle.h) | 112,178 bytes |
| [web/include/GL/glext.h](../../../../../../../../vendor/gl4es/web/include/GL/glext.h) | 645,059 bytes |
| [web/include/GL/glu.h](../../../../../../../../vendor/gl4es/web/include/GL/glu.h) | 17,608 bytes |
| [web/include/GL/glu_mangle.h](../../../../../../../../vendor/gl4es/web/include/GL/glu_mangle.h) | 3,401 bytes |
| [web/include/GL/glx.h](../../../../../../../../vendor/gl4es/web/include/GL/glx.h) | 17,728 bytes |
| [web/include/GL/glx_mangle.h](../../../../../../../../vendor/gl4es/web/include/GL/glx_mangle.h) | 3,545 bytes |
| [web/include/GL/glxext.h](../../../../../../../../vendor/gl4es/web/include/GL/glxext.h) | 44,880 bytes |
| [web/include/GL/internal/dri_interface.h](../../../../../../../../vendor/gl4es/web/include/GL/internal/dri_interface.h) | 29,817 bytes |
| [web/include/GLES/egl.h](../../../../../../../../vendor/gl4es/web/include/GLES/egl.h) | 386 bytes |
| [web/include/GLES/gl.h](../../../../../../../../vendor/gl4es/web/include/GLES/gl.h) | 35,102 bytes |
| [web/include/GLES/gl2.h](../../../../../../../../vendor/gl4es/web/include/GLES/gl2.h) | 32,491 bytes |
| [web/include/GLES/gl2ext.h](../../../../../../../../vendor/gl4es/web/include/GLES/gl2ext.h) | 89,413 bytes |
| [web/include/GLES/gl2platform.h](../../../../../../../../vendor/gl4es/web/include/GLES/gl2platform.h) | 939 bytes |
| [web/include/GLES/gl3.h](../../../../../../../../vendor/gl4es/web/include/GLES/gl3.h) | 70,318 bytes |
| [web/include/GLES/gl3ext.h](../../../../../../../../vendor/gl4es/web/include/GLES/gl3ext.h) | 765 bytes |
| [web/include/GLES/gl3platform.h](../../../../../../../../vendor/gl4es/web/include/GLES/gl3platform.h) | 939 bytes |
| [web/include/GLES/glext.h](../../../../../../../../vendor/gl4es/web/include/GLES/glext.h) | 65,276 bytes |
| [web/include/GLES/glplatform.h](../../../../../../../../vendor/gl4es/web/include/GLES/glplatform.h) | 931 bytes |
| [web/include/KHR/khrplatform.h](../../../../../../../../vendor/gl4es/web/include/KHR/khrplatform.h) | 9,868 bytes |
| [web/include/android_debug.h](../../../../../../../../vendor/gl4es/web/include/android_debug.h) | 322 bytes |
| [web/include/gl4eshint.h](../../../../../../../../vendor/gl4es/web/include/gl4eshint.h) | 1,622 bytes |
| [web/include/gl4esinit.h](../../../../../../../../vendor/gl4es/web/include/gl4esinit.h) | 935 bytes |
| [web/include/khash.h](../../../../../../../../vendor/gl4es/web/include/khash.h) | 23,181 bytes |
| [web/lib/libGL.a](../../../../../../../../vendor/gl4es/web/lib/libGL.a) | 3,078,212 bytes |
