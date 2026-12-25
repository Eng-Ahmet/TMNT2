# SDL platform dependency

[Handbook](../../../../../../../../.agent/skills/tmnt-maintenance/references/project/README.md) · [Related guide](../../../../../../../../.agent/rules/web.md)

`vendor/sdl3`

## Responsibility

SDL headers and integration assets support the platform layer. Which interfaces are used depends on the selected build.

## Where to start

Follow the includes in the browser platform implementation and the web build module. Keep input mapping decisions in the application controller code.

## What to check

Check focus changes, held controls and release events in the affected build. Compare a second input device to isolate mapping errors.

<!-- DIRECTORY INDEX -->

[Parent chapter](../README.md) · [Source directory](../../../../../../../../vendor/sdl3)

## File index

The links open source files. Symbols are a selection of names found in the file.

| File | Symbols, dimensions or size |
| --- | --- |
| [web/include/SDL3/SDL.h](../../../../../../../../vendor/sdl3/web/include/SDL3/SDL.h) | 3,076 bytes |
| [web/include/SDL3/SDL_assert.h](../../../../../../../../vendor/sdl3/web/include/SDL3/SDL_assert.h) | 28,704 bytes |
| [web/include/SDL3/SDL_asyncio.h](../../../../../../../../vendor/sdl3/web/include/SDL3/SDL_asyncio.h) | 24,000 bytes |
| [web/include/SDL3/SDL_atomic.h](../../../../../../../../vendor/sdl3/web/include/SDL3/SDL_atomic.h) | 26,049 bytes |
| [web/include/SDL3/SDL_audio.h](../../../../../../../../vendor/sdl3/web/include/SDL3/SDL_audio.h) | 99,721 bytes |
| [web/include/SDL3/SDL_begin_code.h](../../../../../../../../vendor/sdl3/web/include/SDL3/SDL_begin_code.h) | 18,635 bytes |
| [web/include/SDL3/SDL_bits.h](../../../../../../../../vendor/sdl3/web/include/SDL3/SDL_bits.h) | 4,542 bytes |
| [web/include/SDL3/SDL_blendmode.h](../../../../../../../../vendor/sdl3/web/include/SDL3/SDL_blendmode.h) | 9,544 bytes |
| [web/include/SDL3/SDL_camera.h](../../../../../../../../vendor/sdl3/web/include/SDL3/SDL_camera.h) | 21,643 bytes |
| [web/include/SDL3/SDL_clipboard.h](../../../../../../../../vendor/sdl3/web/include/SDL3/SDL_clipboard.h) | 12,766 bytes |
| [web/include/SDL3/SDL_close_code.h](../../../../../../../../vendor/sdl3/web/include/SDL3/SDL_close_code.h) | 1,608 bytes |
| [web/include/SDL3/SDL_copying.h](../../../../../../../../vendor/sdl3/web/include/SDL3/SDL_copying.h) | 1,006 bytes |
| [web/include/SDL3/SDL_cpuinfo.h](../../../../../../../../vendor/sdl3/web/include/SDL3/SDL_cpuinfo.h) | 11,733 bytes |
| [web/include/SDL3/SDL_dialog.h](../../../../../../../../vendor/sdl3/web/include/SDL3/SDL_dialog.h) | 14,881 bytes |
| [web/include/SDL3/SDL_dlopennote.h](../../../../../../../../vendor/sdl3/web/include/SDL3/SDL_dlopennote.h) | 9,020 bytes |
| [web/include/SDL3/SDL_egl.h](../../../../../../../../vendor/sdl3/web/include/SDL3/SDL_egl.h) | 111,296 bytes |
| [web/include/SDL3/SDL_endian.h](../../../../../../../../vendor/sdl3/web/include/SDL3/SDL_endian.h) | 20,807 bytes |
| [web/include/SDL3/SDL_error.h](../../../../../../../../vendor/sdl3/web/include/SDL3/SDL_error.h) | 7,321 bytes |
| [web/include/SDL3/SDL_events.h](../../../../../../../../vendor/sdl3/web/include/SDL3/SDL_events.h) | 73,247 bytes |
| [web/include/SDL3/SDL_filesystem.h](../../../../../../../../vendor/sdl3/web/include/SDL3/SDL_filesystem.h) | 23,479 bytes |
| [web/include/SDL3/SDL_gamepad.h](../../../../../../../../vendor/sdl3/web/include/SDL3/SDL_gamepad.h) | 61,130 bytes |
| [web/include/SDL3/SDL_gpu.h](../../../../../../../../vendor/sdl3/web/include/SDL3/SDL_gpu.h) | 187,962 bytes |
| [web/include/SDL3/SDL_guid.h](../../../../../../../../vendor/sdl3/web/include/SDL3/SDL_guid.h) | 3,536 bytes |
| [web/include/SDL3/SDL_haptic.h](../../../../../../../../vendor/sdl3/web/include/SDL3/SDL_haptic.h) | 46,536 bytes |
| [web/include/SDL3/SDL_hidapi.h](../../../../../../../../vendor/sdl3/web/include/SDL3/SDL_hidapi.h) | 22,607 bytes |
| [web/include/SDL3/SDL_hints.h](../../../../../../../../vendor/sdl3/web/include/SDL3/SDL_hints.h) | 172,322 bytes |
| [web/include/SDL3/SDL_init.h](../../../../../../../../vendor/sdl3/web/include/SDL3/SDL_init.h) | 21,357 bytes |
| [web/include/SDL3/SDL_intrin.h](../../../../../../../../vendor/sdl3/web/include/SDL3/SDL_intrin.h) | 14,270 bytes |
| [web/include/SDL3/SDL_iostream.h](../../../../../../../../vendor/sdl3/web/include/SDL3/SDL_iostream.h) | 54,927 bytes |
| [web/include/SDL3/SDL_joystick.h](../../../../../../../../vendor/sdl3/web/include/SDL3/SDL_joystick.h) | 53,588 bytes |
| [web/include/SDL3/SDL_keyboard.h](../../../../../../../../vendor/sdl3/web/include/SDL3/SDL_keyboard.h) | 22,100 bytes |
| [web/include/SDL3/SDL_keycode.h](../../../../../../../../vendor/sdl3/web/include/SDL3/SDL_keycode.h) | 27,044 bytes |
| [web/include/SDL3/SDL_loadso.h](../../../../../../../../vendor/sdl3/web/include/SDL3/SDL_loadso.h) | 5,327 bytes |
| [web/include/SDL3/SDL_locale.h](../../../../../../../../vendor/sdl3/web/include/SDL3/SDL_locale.h) | 4,643 bytes |
| [web/include/SDL3/SDL_log.h](../../../../../../../../vendor/sdl3/web/include/SDL3/SDL_log.h) | 17,523 bytes |
| [web/include/SDL3/SDL_main.h](../../../../../../../../vendor/sdl3/web/include/SDL3/SDL_main.h) | 28,176 bytes |
| [web/include/SDL3/SDL_main_impl.h](../../../../../../../../vendor/sdl3/web/include/SDL3/SDL_main_impl.h) | 5,997 bytes |
| [web/include/SDL3/SDL_messagebox.h](../../../../../../../../vendor/sdl3/web/include/SDL3/SDL_messagebox.h) | 8,408 bytes |
| [web/include/SDL3/SDL_metal.h](../../../../../../../../vendor/sdl3/web/include/SDL3/SDL_metal.h) | 3,467 bytes |
| [web/include/SDL3/SDL_misc.h](../../../../../../../../vendor/sdl3/web/include/SDL3/SDL_misc.h) | 2,999 bytes |
| [web/include/SDL3/SDL_mouse.h](../../../../../../../../vendor/sdl3/web/include/SDL3/SDL_mouse.h) | 32,532 bytes |
| [web/include/SDL3/SDL_mutex.h](../../../../../../../../vendor/sdl3/web/include/SDL3/SDL_mutex.h) | 37,877 bytes |
| [web/include/SDL3/SDL_oldnames.h](../../../../../../../../vendor/sdl3/web/include/SDL3/SDL_oldnames.h) | 80,829 bytes |
| [web/include/SDL3/SDL_opengl.h](../../../../../../../../vendor/sdl3/web/include/SDL3/SDL_opengl.h) | 129,784 bytes |
| [web/include/SDL3/SDL_opengl_glext.h](../../../../../../../../vendor/sdl3/web/include/SDL3/SDL_opengl_glext.h) | 877,283 bytes |
| [web/include/SDL3/SDL_opengles.h](../../../../../../../../vendor/sdl3/web/include/SDL3/SDL_opengles.h) | 1,282 bytes |
| [web/include/SDL3/SDL_opengles2.h](../../../../../../../../vendor/sdl3/web/include/SDL3/SDL_opengles2.h) | 1,666 bytes |
| [web/include/SDL3/SDL_opengles2_gl2.h](../../../../../../../../vendor/sdl3/web/include/SDL3/SDL_opengles2_gl2.h) | 43,594 bytes |
| [web/include/SDL3/SDL_opengles2_gl2ext.h](../../../../../../../../vendor/sdl3/web/include/SDL3/SDL_opengles2_gl2ext.h) | 245,254 bytes |
| [web/include/SDL3/SDL_opengles2_gl2platform.h](../../../../../../../../vendor/sdl3/web/include/SDL3/SDL_opengles2_gl2platform.h) | 673 bytes |
| [web/include/SDL3/SDL_opengles2_khrplatform.h](../../../../../../../../vendor/sdl3/web/include/SDL3/SDL_opengles2_khrplatform.h) | 11,442 bytes |
| [web/include/SDL3/SDL_openxr.h](../../../../../../../../vendor/sdl3/web/include/SDL3/SDL_openxr.h) | 8,109 bytes |
| [web/include/SDL3/SDL_pen.h](../../../../../../../../vendor/sdl3/web/include/SDL3/SDL_pen.h) | 8,492 bytes |
| [web/include/SDL3/SDL_pixels.h](../../../../../../../../vendor/sdl3/web/include/SDL3/SDL_pixels.h) | 61,153 bytes |
| [web/include/SDL3/SDL_platform.h](../../../../../../../../vendor/sdl3/web/include/SDL3/SDL_platform.h) | 2,029 bytes |
| [web/include/SDL3/SDL_platform_defines.h](../../../../../../../../vendor/sdl3/web/include/SDL3/SDL_platform_defines.h) | 12,692 bytes |
| [web/include/SDL3/SDL_power.h](../../../../../../../../vendor/sdl3/web/include/SDL3/SDL_power.h) | 4,337 bytes |
| [web/include/SDL3/SDL_process.h](../../../../../../../../vendor/sdl3/web/include/SDL3/SDL_process.h) | 18,931 bytes |
| [web/include/SDL3/SDL_properties.h](../../../../../../../../vendor/sdl3/web/include/SDL3/SDL_properties.h) | 20,943 bytes |
| [web/include/SDL3/SDL_rect.h](../../../../../../../../vendor/sdl3/web/include/SDL3/SDL_rect.h) | 19,609 bytes |
| [web/include/SDL3/SDL_render.h](../../../../../../../../vendor/sdl3/web/include/SDL3/SDL_render.h) | 130,865 bytes |
| [web/include/SDL3/SDL_revision.h](../../../../../../../../vendor/sdl3/web/include/SDL3/SDL_revision.h) | 2,151 bytes |
| [web/include/SDL3/SDL_scancode.h](../../../../../../../../vendor/sdl3/web/include/SDL3/SDL_scancode.h) | 17,675 bytes |
| [web/include/SDL3/SDL_sensor.h](../../../../../../../../vendor/sdl3/web/include/SDL3/SDL_sensor.h) | 10,819 bytes |
| [web/include/SDL3/SDL_stdinc.h](../../../../../../../../vendor/sdl3/web/include/SDL3/SDL_stdinc.h) | 212,041 bytes |
| [web/include/SDL3/SDL_storage.h](../../../../../../../../vendor/sdl3/web/include/SDL3/SDL_storage.h) | 26,653 bytes |
| [web/include/SDL3/SDL_surface.h](../../../../../../../../vendor/sdl3/web/include/SDL3/SDL_surface.h) | 72,762 bytes |
| [web/include/SDL3/SDL_system.h](../../../../../../../../vendor/sdl3/web/include/SDL3/SDL_system.h) | 30,964 bytes |
| [web/include/SDL3/SDL_test.h](../../../../../../../../vendor/sdl3/web/include/SDL3/SDL_test.h) | 2,017 bytes |
| [web/include/SDL3/SDL_test_assert.h](../../../../../../../../vendor/sdl3/web/include/SDL3/SDL_test_assert.h) | 3,294 bytes |
| [web/include/SDL3/SDL_test_common.h](../../../../../../../../vendor/sdl3/web/include/SDL3/SDL_test_common.h) | 9,097 bytes |
| [web/include/SDL3/SDL_test_compare.h](../../../../../../../../vendor/sdl3/web/include/SDL3/SDL_test_compare.h) | 2,855 bytes |
| [web/include/SDL3/SDL_test_crc32.h](../../../../../../../../vendor/sdl3/web/include/SDL3/SDL_test_crc32.h) | 3,735 bytes |
| [web/include/SDL3/SDL_test_font.h](../../../../../../../../vendor/sdl3/web/include/SDL3/SDL_test_font.h) | 5,674 bytes |
| [web/include/SDL3/SDL_test_fuzzer.h](../../../../../../../../vendor/sdl3/web/include/SDL3/SDL_test_fuzzer.h) | 13,576 bytes |
| [web/include/SDL3/SDL_test_harness.h](../../../../../../../../vendor/sdl3/web/include/SDL3/SDL_test_harness.h) | 5,525 bytes |
| [web/include/SDL3/SDL_test_log.h](../../../../../../../../vendor/sdl3/web/include/SDL3/SDL_test_log.h) | 2,654 bytes |
| [web/include/SDL3/SDL_test_md5.h](../../../../../../../../vendor/sdl3/web/include/SDL3/SDL_test_md5.h) | 4,755 bytes |
| [web/include/SDL3/SDL_test_memory.h](../../../../../../../../vendor/sdl3/web/include/SDL3/SDL_test_memory.h) | 2,008 bytes |
| [web/include/SDL3/SDL_thread.h](../../../../../../../../vendor/sdl3/web/include/SDL3/SDL_thread.h) | 24,327 bytes |
| [web/include/SDL3/SDL_time.h](../../../../../../../../vendor/sdl3/web/include/SDL3/SDL_time.h) | 8,988 bytes |
| [web/include/SDL3/SDL_timer.h](../../../../../../../../vendor/sdl3/web/include/SDL3/SDL_timer.h) | 15,137 bytes |
| [web/include/SDL3/SDL_touch.h](../../../../../../../../vendor/sdl3/web/include/SDL3/SDL_touch.h) | 6,537 bytes |
| [web/include/SDL3/SDL_tray.h](../../../../../../../../vendor/sdl3/web/include/SDL3/SDL_tray.h) | 21,319 bytes |
| [web/include/SDL3/SDL_version.h](../../../../../../../../vendor/sdl3/web/include/SDL3/SDL_version.h) | 6,007 bytes |
| [web/include/SDL3/SDL_video.h](../../../../../../../../vendor/sdl3/web/include/SDL3/SDL_video.h) | 145,985 bytes |
| [web/include/SDL3/SDL_vulkan.h](../../../../../../../../vendor/sdl3/web/include/SDL3/SDL_vulkan.h) | 12,184 bytes |
| [web/include/build_config/SDL_build_config.h](../../../../../../../../vendor/sdl3/web/include/build_config/SDL_build_config.h) | 2,082 bytes |
| [web/include/build_config/SDL_build_config.h.cmake](../../../../../../../../vendor/sdl3/web/include/build_config/SDL_build_config.h.cmake) | 20,632 bytes |
| [web/include/build_config/SDL_build_config_android.h](../../../../../../../../vendor/sdl3/web/include/build_config/SDL_build_config_android.h) | 5,779 bytes |
| [web/include/build_config/SDL_build_config_ios.h](../../../../../../../../vendor/sdl3/web/include/build_config/SDL_build_config_ios.h) | 6,232 bytes |
| [web/include/build_config/SDL_build_config_macos.h](../../../../../../../../vendor/sdl3/web/include/build_config/SDL_build_config_macos.h) | 7,131 bytes |
| [web/include/build_config/SDL_build_config_minimal.h](../../../../../../../../vendor/sdl3/web/include/build_config/SDL_build_config_minimal.h) | 3,243 bytes |
| [web/include/build_config/SDL_build_config_windows.h](../../../../../../../../vendor/sdl3/web/include/build_config/SDL_build_config_windows.h) | 8,602 bytes |
| [web/include/build_config/SDL_build_config_wingdk.h](../../../../../../../../vendor/sdl3/web/include/build_config/SDL_build_config_wingdk.h) | 6,476 bytes |
| [web/include/build_config/SDL_build_config_xbox.h](../../../../../../../../vendor/sdl3/web/include/build_config/SDL_build_config_xbox.h) | 6,285 bytes |
| [web/include/build_config/SDL_revision.h.cmake](../../../../../../../../vendor/sdl3/web/include/build_config/SDL_revision.h.cmake) | 1,324 bytes |
| [web/lib/libSDL3.a](../../../../../../../../vendor/sdl3/web/lib/libSDL3.a) | 2,778,890 bytes |
