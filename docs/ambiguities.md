# Interpretations

| Question | Choice and reason | Risk |
|---|---|---|
| Is the skeleton required? | The brief says it is provided and permits other platforms. Use original C++ and platform drawing APIs to avoid any third-party runtime or redistribution of starter binaries. | A reviewer expecting the original Visual Studio solution must use the build command instead. |
| Which points are nearest? | Keep a lattice point if its closed unit square intersects the circumference. Each point is then a nearest neighbour of some point on the curve. Clip to the 20 by 20 lattice. | Exact ties select both neighbours, so diagonal arcs can be thicker than a single-pixel trace. |
| What are the bounds? | Use the smallest and largest distances from the original center to selected point centers. Empty selections have no bounds. | Equal distances produce overlapping lines. Dot edges can extend beyond the rings. |
| What constitutes a fit? | Minimize algebraic error for the circle. Reject nonunique or singular inputs. | Outliers and short arcs can bias this objective relative to perpendicular distance. |
| Two programs or one? | Provide two native executables and two directly addressable browser modes, with one canvas visible at a time. | In-browser switching clears the active drawing. |
| When does the week begin? | The brief gives a duration without a receipt timestamp. The candidate controls the actual return. | A public deployment alone cannot prove timely submission. |
