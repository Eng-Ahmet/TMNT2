# Web build and testing

Use PC game assets, CMake 3.26 or newer and an activated [Emscripten SDK](https://emscripten.org/docs/getting_started/downloads.html) 5.0.2 or newer. On Windows, install [MSYS2](https://www.msys2.org/), run `pacman -S make` in its terminal and add `C:\msys64\usr\bin` to PATH.

Run `emsdk_env.bat` from the SDK directory in cmd.exe. In the same session, change to the project root and check the [region](regions.md). Use ON for EU. Both Web presets share build/web, so check the source path and configuration before reuse.

```bat
cmake --preset web-release -DOPT_EU_BUILD=OFF
cmake --build --preset web-release
cd bin\web\opengl\release
```

## Local assets

Run `emrun --no_browser --serve_after_close --port 6931 index.html`. Open http://localhost:6931/ in a browser with WebAssembly SIMD support. Select the local game asset folder when prompted.

## Streaming assets

Remote filesystem mode requires HTTP range requests. Use a range-capable server such as nginx or RangeHTTPServer. Keep original files in place. In the release output, make the matching data/na or data/eu folder and the shared Common files available through local copies or links. Check the paths requested by the browser. The [Windows helper](../../scripts/web/serve-range.bat) illustrates the links. It removes existing directory links and binds to all interfaces, so inspect its targets first. For local testing, use loopback from the release output.

```bat
python -m pip install rangehttpserver
python -m RangeHTTPServer --bind 127.0.0.1 6931
```

Open http://localhost:6931/?rfs and check for successful partial responses in the browser network panel. Avoid exposing original assets over a public server.

## Browser behavior

- Query parameters include `rfs` for streaming, `mobile` for touch controls on desktop and `lang=en` for EU language selection. EU also supports fr, de, es and it.
- Movie playback is unavailable. See [CRI support](web-cri.md).
- Adjust the touch stick under Options → Control Setting. The mobile attack mappings are A → A, B → A and C → B. To lift, press Guard then B.
- When replacing [GL4ES](https://github.com/ptitSeb/gl4es), preserve the [RenderWare buffer adaptation](https://github.com/xntrz/gl4es/commit/cb429bd4ec1dbc4292c2adb8cd233604fdf2cf24) to avoid uploading static geometry every frame.
