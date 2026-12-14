# Traceability

See [requirements](../spec/requirements.json) for the planned acceptance checks.

R01–R06, F02–F04 → src/geometry.cpp → tests/geometry.cpp → sh test.sh

T01, T03, F01 → src/windows.cpp → sh windows.sh → build/Raster.exe and build/Fit.exe

R01–R06, F01–F04 → site/app.js → tests/browser.py → desktop and touch viewports

E01 → src/geometry.cpp, src/windows.cpp, site/app.js → tests/geometry.cpp and tests/browser.py → vertical and tilted fits, degenerate data and reset

T02, Q01, Q02 → README.md, docs/algorithms.md → clean clone and implementation review
