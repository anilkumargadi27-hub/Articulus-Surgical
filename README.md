# Locus · Interactive geometry in C++

[**Open the live demo**](https://articulus-locus.onrender.com/) · [Fit points](https://articulus-locus.onrender.com/#fit) · [Verification](docs/verification-report.md)

Draw a circle to see which of 400 points represent its edge, or select points and fit a circle or a rotated ellipse.

![A circle centered between dots, 48 highlighted points, two red bounds and the measured radii](docs/raster.png)

## Try it

| Program | Input | Result |
|---|---|---|
| 1 · Rasterize | Press between dots, drag and release | The exact center stays fixed. The thick blue circle shows the requested radius. Thin red rings bound the blue points. A new drag starts over. |
| 2 · Fit points | Click or tap to toggle dots. Press **G** or choose **Fit circle**. | A least-squares circle for three or more non-collinear points. **C** clears everything. |
| Extra credit | Select at least five points around an oval and press **E** | A rotated ellipse when the data admits a stable fit. |

For a quick check, select (5,10), (15,10), (10,5) and (10,15), counting from zero at the top left. Press **G**. The center should be (10,10) and the radius 5. In the browser you can also focus the fitting grid, move with the arrow keys and toggle with Space.

## Run locally

The browser runs the C++ engine through WebAssembly. Python 3 is enough to serve the checked-in build. Run these commands from a terminal with Git and Python 3.

```sh
git clone https://github.com/anilkumargadi27-hub/Articulus-Surgical.git
cd Articulus-Surgical
python -m http.server 8090 --bind 127.0.0.1 --directory site
```

Open [localhost](http://127.0.0.1:8090/) in a WebAssembly-capable browser. Use HTTP because the page fetches the module. Stop the server with Ctrl+C.

### Rebuild and test

From the repository root on Linux with Python 3, pip, a POSIX shell and g++ installed, run the following. The pinned Zig package supplies the cross-compiler and linker. No additional library is linked to the geometry engine.

```sh
python -m pip install --target .tools ziglang==0.13.0
sh build.sh
sh test.sh
sh windows.sh
```

The first script replaces `site/geometry.wasm`. The second compiles and runs native geometry tests. The third builds `build/Raster.exe` and `build/Fit.exe` for 64-bit Windows. Run each on Windows using the mouse and keys above. Escape closes the native window.

On Windows with Visual Studio C++ tools, the equivalent native build in a Developer Command Prompt is

```bat
cl /EHsc /O2 src\geometry.cpp src\windows.cpp user32.lib gdi32.lib /Fe:Raster.exe /link /SUBSYSTEM:WINDOWS
cl /EHsc /O2 /DFIT_POINTS src\geometry.cpp src\windows.cpp user32.lib gdi32.lib /Fe:Fit.exe /link /SUBSYSTEM:WINDOWS
```

For browser tests, start the local server again. In a second terminal at the repository root, install Playwright in a development environment and run

```sh
python -m pip install playwright==1.62.0
python -m playwright install chromium --only-shell
python tests/browser.py http://127.0.0.1:8090/
```

An existing Chromium executable can be used instead of the browser download by appending `--browser /path/to/chromium` to the test command. Replace the localhost URL with the live URL to exercise Render. Playwright is only used for testing.

## Design

The same C++ source powers both Windows programs and the browser. Each dot owns a square of positions nearest to that dot. Testing a circle against those squares avoids arbitrary angle sampling. Fitting uses centered coordinates to reduce cancellation and rejects singular data. [Algorithm details and limits](docs/algorithms.md) · [Design decisions](docs/decisions.md)

| Path | Purpose |
|---|---|
| `src/` | C++ geometry, shared interface and Windows GDI input and drawing |
| `site/` | HTML, CSS, Canvas adapter and compiled WebAssembly |
| `tests/` | Numerical checks and browser interaction tests |
| `spec/`, `docs/` | Requirements, rationale, evidence and screenshot |
| `render.yaml` | Static deployment from main, publishing only site/ |

| Environment variables | Required | Purpose |
|---|---|---|
| None | No | All computation runs locally in each window or tab. |

After a kernel change, rebuild and commit the module with its source. Render checks that the module exists before publishing. No backend or database is needed.
