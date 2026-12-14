# Traceability

The IDs match [the requirements register](../spec/requirements.json). The last column identifies evidence in the [verification report](verification-report.md).

| ID | Implementation | Test | Evidence |
|---|---|---|---|
| T01 | src/geometry.cpp, src/windows.cpp, site/app.js | Inspect headers, native imports and Wasm imports | Build |
| T02 | README.md, build.sh, test.sh, windows.sh | Fresh public clone and local HTTP run | Clone |
| T03 | windows.sh, src/windows.cpp | Check PE headers of both programs | Build |
| D01 | Candidate submission channel | Compare receipt with return receipt | Timing |
| Q01 | docs/algorithms.md | Check derivation against exact and noisy inputs | Geometry |
| Q02 | src/geometry.h, docs/architecture.md | Warnings as errors and implementation review | Build |
| R01 | site/app.js paint, src/windows.cpp draw | tests/browser.py colors | Browser |
| R02 | src/geometry.cpp beginDrag and drag | tests/geometry.cpp fractional center | Geometry |
| R03 | src/geometry.cpp release and rasterize | tests/geometry.cpp intersections and ties | Geometry |
| R04 | site/app.js ring, src/windows.cpp ring | tests/browser.py colors and bounds | Browser, screenshot |
| R05 | site/app.js position, src/windows.cpp View | tests/browser.py viewport resize | Browser |
| R06 | src/geometry.cpp beginDrag | tests/browser.py second pointer press | Browser |
| F01 | windows.sh, site/app.js mode | Separate builds and fit navigation | Build, browser |
| F02 | src/geometry.cpp toggle | tests/browser.py repeated tap | Browser |
| F03 | src/geometry.cpp fitCircle | tests/geometry.cpp and tests/browser.py | Geometry, browser |
| F04 | src/geometry.cpp clearGrid | tests/browser.py C and color count | Browser |
| E01 | src/geometry.cpp fitEllipse and both adapters | tests/geometry.cpp and tests/browser.py | Geometry, browser |
