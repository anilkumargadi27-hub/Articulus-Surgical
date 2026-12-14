# Architecture decisions

1. **One C++ kernel.** The hiring brief prioritizes original C++ and no third-party libraries. Fixed-size state and platform APIs replace a graphics dependency. Windows uses GDI, and the browser uses the same kernel compiled to WebAssembly. The compiler is a build tool.
2. **Static delivery.** There is no server-side state. Render serves HTML, CSS, JavaScript and the compiled module. Checking in the small binary makes hosting independent of compiler availability. Rebuild it when the C++ changes.
3. **Continuous grid coordinates.** A uniform scale and two offsets preserve circles through resizing. Quantization occurs only for hits on selectable points. Enumerating 400 cells gives a fixed work bound even for a very large radius.
4. **Independent adapters.** Windows and browser input feed the same operations. Only drawing, navigation and feedback are platform-specific. This permits geometry tests without opening a window.
