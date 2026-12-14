# Official input

[Drive folder](https://drive.google.com/drive/folders/12exq9xqBJ4ITEnxz9xUHCtMTkr5sbsh-) contained one file, `Assignment.zip` (149,210 bytes, SHA-256 `3012d7d4590374e65fe5e8113630f71b36a054a33163417ec9fd7c0f3c50d9b4`). Both archives passed CRC checks.

| Inside the outer Assignment folder | Contents |
|---|---|
| Assignment.docx | Guidelines, both problems, extra credit, two embedded PNGs showing the grid and the rendered circles |
| Assignment.zip | Starter project listed below |

All paths in the inner archive are relative to its Assignment folder.

| Path | Role |
|---|---|
| Assignment.sln | Visual Studio 2013, Win32 Debug and Release |
| Assignment/Assignment.vcxproj | v120, console application, links glut32 |
| Assignment/Assignment.vcxproj.filters | IDE file groups |
| Assignment/main.cpp | Creates a 400 px window and starts GLUT |
| Assignment/Canvas.h | Base interface and singleton |
| Assignment/Canvas.cpp | Rendering, resize, keyboard and mouse buttons, no motion callback |
| Assignment/MyCanvas.h | Derived event interface |
| Assignment/MyCanvas.cpp | Sample dot, circle, event logging and Escape |
| Assignment/glut.h | GLUT declarations including motion |
| Assignment/glut32.lib | x86 import library |
| Assignment/glut32.dll | x86 Windows runtime |

The document is the requirements source. No sample coordinates, file naming scheme, required screenshot, README template or deployment target appears in it. The project and example images are inputs for inspection only.
