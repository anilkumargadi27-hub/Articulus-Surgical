# Geometry notes

## Mapping and sampling

The top-left dot is (0,0). Let the spacing be the shorter canvas dimension divided by 21. Center the 19 intervals of the grid in the available space. Subtract the resulting offset and divide by the spacing to convert input into grid units. Only a point-selection click is rounded, and a hit must be within 0.4 steps of a dot. A circle center keeps its fractional coordinates.

For each dot let u and v be absolute coordinate differences from the center. Its nearest-neighbour region on the infinite lattice is its unit square. The minimum squared center distance to the square is

    max(u − 0.5, 0)² + max(v − 0.5, 0)²

and the maximum is

    (u + 0.5)² + (v + 0.5)².

By continuity, every distance in between occurs in the square. Include the dot exactly when the squared radius is in this interval, allowing a tiny numerical tolerance. This retains ties, includes tangencies and clips outside the grid. A zero-radius click selects the nearest cell or cells. The minimum and maximum selected center distances give tight concentric bounds. Equal bounds can coincide. No bounds are drawn for an empty set.

## Circle

Subtract the mean point from every selected point and let q = x² + y² in those coordinates. Minimize the sum of squared residuals of q − 2ux − 2vy − k. Because centered x and y sum to zero, k is mean(q). The remaining equations are

    [ Σx²  Σxy ] [ u ]       [ Σxq ]
    [ Σxy  Σy² ] [ v ] = ½ × [ Σyq ]

Add the mean back to (u,v) and take radius √(u² + v² + k). Reject a determinant close to zero relative to the squared trace. This is an algebraic fit. A short noisy arc can yield an unexpectedly large circle.

## Ellipse

Center the points and divide by ten grid units. Fit x² + y² + a(x² − y²) + 2bxy + dx + ey + f = 0 in least squares. Fixing the quadratic trace at two eliminates the all-zero solution. Solve the five normal equations with partial pivoting. The quadratic matrix has diagonal 1+a and 1−a, off-diagonal b, and eigenvalues 1 ± √(a²+b²). Reject singular systems, a nonpositive eigenvalue or a nonpositive translated level.

The center solves twice the matrix times the center equal to (−d,−e). Translate there. Each semi-axis is the square root of the translated level divided by its eigenvalue, scaled back to grid units. The smaller eigenvalue gives the major direction. The choice of direction is arbitrary for a circle. Poorly distributed selections may have no valid ellipse under this objective.

## Cost

Let m be the grid size and n the number selected. Hit testing and drag updates take constant time apart from repainting. Rasterization and rendering each scan m dots. Each fit scans the grid twice and accumulates n contributions. Matrix sizes are fixed at two and five. Total fit time is O(m) with constant auxiliary space beyond the O(m) selection mask.
