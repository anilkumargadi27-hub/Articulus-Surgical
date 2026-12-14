# Verification report

**14 mandatory checks passed.** The fifteenth concerns the actual return date, which this repository cannot establish. Both optional checks were also exercised. [Traceability](traceability.md) links every check to its implementation.

## Evidence

- **Clone.** Cloned public main at `dcf876a` in an empty directory. Installed the pinned compiler, ran all three shell scripts and served the site with the README command. The regenerated Wasm matched Git byte for byte. Both browser viewports passed against this clone. Later documentation changes do not affect this build.
- **Build.** Linux host. GCC compiled the C++ tests as C++11 with pedantic checks and warnings as errors. Both cross-compiled binaries were identified as PE32+ x86-64 Windows GUI programs. The native GUI and MSVC commands have not been run on Windows. The browser executes the shared C++ engine. Node parsed the ES module, and the history scan found no credential-pattern matches before this report.
- **Geometry.** The native suite passed all three groups for rasterization, circles and ellipses. Reproduce with `sh test.sh`.
- **Browser.** Ran [the live site](https://articulus-locus.onrender.com/) without login in fresh Chromium contexts at 1280 × 850 and 390 × 844, including touch point selection. Render deployment `dep-dcg4cfvb9u1s73etule0` automatically deployed `f4737ad`. HTTP 200 at root. The HTML, CSS, JS, SVG and Wasm files matched the local bytes. No console errors, page errors, failed requests or HTTP errors in either flow. The test host required its local network proxy and trusted CA. A local Chromium executable was used after the default browser download was unavailable.
- **Timing.** The assignment specifies seven days. Publishing code does not confirm submission or the candidate's receipt date.

## Results

| ID | Status | Observation |
|---|---|---|
| T01 | PASS | New C++ implementation with Win32 system APIs and browser Canvas. No starter binaries, external numerical libraries or application packages. |
| T02 | PASS | Clean build and HTTP run described above. |
| T03 | PASS | Windows target provided and cross-compiled. Runtime check restricted to browser and native Linux geometry. |
| D01 | N/A | Actual return is outside repository and hosting scope. No submission receipt. |
| Q01 | PASS | [Derivations](algorithms.md) cover nearest cells, centered least squares, ellipse validation, work and space. |
| Q02 | PASS | Shared state and constants are internal to the geometry module. Platform layers handle events and drawing. Strict native test build passed. |
| R01 | PASS | Pixel sampling found all 400 initial gray centers and no blue or red pixels. |
| R02 | PASS | Drag from (5.25, 7.75) to (8.25, 11.75) kept its center and yielded radius 5. |
| R03 | PASS | Unit circle around (10,10) selected eight adjacent cells. Corner tie selected four. Off-grid case selected none. |
| R04 | PASS | Unit example gave bounds 1 and √2. Browser showed thick blue and thin red rings with bounds spanning radius 6. [Actual capture](raster.png). |
| R05 | PASS | Selection count and red boundaries survived a viewport change. |
| R06 | PASS | Second press cleared previous points and bounds before release. |
| F01 | PASS | Separate Raster.exe and Fit.exe builds. Browser fit view started with an empty selection. |
| F02 | PASS | Two taps at the same location returned to zero selected points. |
| F03 | PASS | G produced center (10,10), radius 5. Native noisy example yielded √19. Too few points and collinear inputs were rejected. |
| F04 | PASS | C restored 400 gray dots and cleared radius. |
| E01 | PASS | Vertical ellipse recovered semi-axes 10 and 5. Tilted data produced a 45° direction. Browser ellipse selection and clear passed. |

## Reviewer assessment

Self-assessment, ordered by the explicit brief first. These are engineering judgments, not employer scores.

| Area | Score out of 5 | Basis |
|---|---|---|
| Required behavior | 4 | Both browser flows verified. Windows interaction remains untested. |
| Algorithms and efficiency | 5 | Bounded work, tie policy and reproducible numerical checks. |
| Structure and documentation | 4 | One kernel and platform adapters. One board per process. |
| Usability | 4 | Desktop, touch, shortcut and validation coverage. |
| Deployment | 5 | Logged-out tests against the auto-deployed build. |
| Setup clarity | 4 | Clean Linux replay, alternative Windows instructions untested. |
| History | 4 | Separate scope, geometry, interface, extension and documentation commits. |
