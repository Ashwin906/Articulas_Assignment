# Articulus – Software Engineer (C++) Assignment

**Candidate:** Ashwin K
**Environment:** Windows, Visual Studio (C++ / Win32), OpenGL / GLUT

## Build & Run Instructions
1. Open the `.sln` file inside `Problem1_CircleRasterization` or `Problem2_BestFitCircle` in Visual Studio.
2. Select **Debug** (or **Release**) and **Win32 (x86)** in the top toolbar.
3. Build (`Ctrl + Shift + B`) and run (`F5`).
4. Ensure `glut32.dll` is in the project/executable directory if not installed system-wide.

## Controls
* **Problem 1 (Circle Rasterization):**
  * **Left-Click & Drag:** Set exact circle center and drag to define radius (live preview).
  * **Release Left Mouse Button:** Rasterize circle onto the 20×20 grid and draw original (thick blue) and inner/outer (thin red) circles.
  * **Click & Drag Again:** Reset previous result and draw a new circle.
  * **ESC:** Exit.
* **Problem 2 (Best-Fit Circle):**
  * **Left-Click on Grid Point:** Toggle point selection between gray and blue.
  * **G:** Compute and display the best-fit circle for the selected points.
  * **C:** Clear all selected points and remove the fitted circle.
  * **ESC:** Exit.

## Architecture & Algorithms
* **Coordinate Separation (`GridModel.h`):** Logical grid space (`[0, 19] × [0, 19]`) is decoupled from canvas pixel coordinates via `gridToCanvas()` and `canvasToGrid()`. The grid dynamically centers and stays square on window resize.
* **Canvas Extensions (`Canvas.h` / `Canvas.cpp`):** Added `glutMotionFunc` forwarding (`onMouseMotion`) for continuous drag previews and floating-point `drawCircle` with configurable `glLineWidth`.
* **Problem 1 (`CircleRasterizer.h`):** Computes Euclidean distance $d$ from the exact (unsnapped) circle center to each logical grid point. Points satisfying $|d - r| \le 0.5$ grid units are highlighted in blue. Inner and outer radii are computed as $\min(d)$ and $\max(d)$ across all highlighted points, safely handling zero-radius and empty selections.
* **Problem 2 (`CircleFitter.h`):** Uses Algebraic Least-Squares circle fitting on the expanded equation $x^2 + y^2 + Ax + By + C = 0$. Builds the $3 \times 3$ normal-equation system and solves it via Gaussian elimination with partial pivoting, then recovers center $(-A/2, -B/2)$ and radius $\sqrt{(A^2 + B^2)/4 - C}$. Validates inputs against fewer than 3 points, collinear/degenerate configurations (near-zero pivot), and invalid/non-finite radii.