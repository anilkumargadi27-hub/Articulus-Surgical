# Execution paths

- `src/geometry.cpp` owns grid flags, pointer state, fitting and shape outputs. `src/geometry.h` declares the shared interface.
- `src/windows.cpp` builds into two Win32 programs. `site/` contains the static browser adapter and compiled kernel.
- `tests/` covers numerical results and interactions. `spec/` and `docs/` record scope and checks.

Each process or browser tab owns one grid. Pointer positions in the display pass through an inverse translation and uniform scale to obtain continuous coordinates. A drag changes the preview until release. A click in fit mode toggles one grid index and invalidates the previous result. A fit command reads the selection and publishes shape parameters or a reason for rejection. Both adapters read the same output and transform it back to screen space. No coordinates leave the device.

The minimum build is the grid, both interaction paths, circle fitting, bounding rings and their reset paths. Extra credit is isolated from the required circle command.
