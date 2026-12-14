#include "geometry.h"
#ifdef __wasm__
static double sqrt(double value) { return __builtin_sqrt(value); }
#else
#include <math.h>
#endif

namespace {
const int Side = 20;
const int Size = Side * Side;
const double HitRadius = 0.4;
const double Tolerance = 1e-12;

struct Board {
    bool marked[Size];
    int total;
    Shape kind;
    double x, y, r, low, high;
    double minor, ux, uy;
};

// A single board per native window or WebAssembly instance.
Board board;
double square(double v) { return v * v; }
double magnitude(double v) { return v < 0 ? -v : v; }
double distance2(double x, double y) { return square(x) + square(y); }

// Lower and upper distances from a coordinate to the edges of a unit cell.
double nearEdge(double delta) { return delta > 0.5 ? delta - 0.5 : 0; }

void rasterize() {
    board.kind = Raster;
    const double r2 = square(board.r);
    for (int i = 0; i < Size; ++i) {
        const double dx = magnitude(i % Side - board.x);
        const double dy = magnitude(i / Side - board.y);
        // A point owns a closed square of positions for which it is nearest.
        // The circle intersects that square iff its radius lies in this interval.
        if (distance2(nearEdge(dx), nearEdge(dy)) > r2 + Tolerance ||
            distance2(dx + 0.5, dy + 0.5) < r2 - Tolerance) continue;
        const double d = sqrt(distance2(dx, dy));
        if (!board.total || d < board.low) board.low = d;
        if (!board.total || d > board.high) board.high = d;
        board.marked[i] = true;
        ++board.total;
    }
}

void centroid(double& x, double& y) {
    x = y = 0;
    for (int i = 0; i < Size; ++i) {
        if (!board.marked[i]) continue;
        x += i % Side;
        y += i / Side;
    }
    x /= board.total;
    y /= board.total;
}
}

int side() { return Side; }
int selected(int i) { return i >= 0 && i < Size && board.marked[i]; }
int count() { return board.total; }
int shape() { return board.kind; }
double centerX() { return board.x; }
double centerY() { return board.y; }
double radius() { return board.r; }
double inner() { return board.low; }
double outer() { return board.high; }

void clearGrid() {
    for (int i = 0; i < Size; ++i) board.marked[i] = false;
    board.total = 0;
    board.kind = Empty;
    board.x = board.y = board.r = board.low = board.high = 0;
}

void beginDrag(double x, double y) {
    clearGrid();
    board.x = x;
    board.y = y;
    board.kind = Preview;
}

void drag(double x, double y) {
    if (board.kind == Preview)
        board.r = sqrt(distance2(x - board.x, y - board.y));
}

void release(double x, double y) {
    if (board.kind != Preview) return;
    drag(x, y);
    rasterize();
}

void toggle(double x, double y) {
    if (x < -HitRadius || y < -HitRadius ||
        x > Side - 1 + HitRadius || y > Side - 1 + HitRadius) return;
    const int col = int(x + 0.5), row = int(y + 0.5);
    if (distance2(x - col, y - row) > square(HitRadius)) return;
    const int i = row * Side + col;
    board.marked[i] = !board.marked[i];
    board.total += board.marked[i] ? 1 : -1;
    board.kind = Empty;
}

int fitCircle() {
    board.kind = Empty;
    if (board.total < 3) return TooFew;
    double mx, my;
    centroid(mx, my);
    // Centering eliminates the intercept from both slope equations.
    double xx = 0, xy = 0, yy = 0, xq = 0, yq = 0;
    for (int i = 0; i < Size; ++i) {
        if (!board.marked[i]) continue;
        const double x = i % Side - mx, y = i / Side - my;
        const double q = distance2(x, y);
        xx += x*x;
        xy += x*y;
        yy += y*y;
        xq += x*q;
        yq += y*q;
    }
    const double det = xx*yy - xy*xy;
    if (det <= Tolerance * square(xx + yy)) return Degenerate;
    const double u = (yy*xq - xy*yq) / (2*det);
    const double v = (xx*yq - xy*xq) / (2*det);
    board.x = mx + u;
    board.y = my + v;
    board.r = sqrt(distance2(u,v) + (xx+yy) / board.total);
    board.kind = Circle;
    return Success;
}

double minorAxis() { return board.minor; }
double axisX() { return board.ux; }
double axisY() { return board.uy; }

namespace {
// Reduce a 5x6 augmented system in place, choosing the strongest remaining
// pivot in each column. Grid coordinates are centered and scaled first.
const int Terms = 5;
bool solve(double (&matrix)[Terms][Terms+1]) {
    for (int col=0; col<Terms; ++col) {
        int best = col;
        for (int row=col+1; row<Terms; ++row)
            if (magnitude(matrix[row][col]) > magnitude(matrix[best][col])) best=row;
        const double pivot = matrix[best][col];
        if (magnitude(pivot) <= Tolerance * board.total) return false;
        for (int j=col; j<=Terms; ++j) {
            const double tmp = matrix[best][j];
            matrix[best][j] = matrix[col][j];
            matrix[col][j] = tmp / pivot;
        }
        for (int row=0; row<Terms; ++row) {
            if (row==col) continue;
            const double factor=matrix[row][col];
            for (int j=col; j<=Terms; ++j) matrix[row][j] -= factor*matrix[col][j];
        }
    }
    return true;
}
}

int fitEllipse() {
    board.kind = Empty;
    if (board.total < Terms) return TooFew;
    double mx, my;
    centroid(mx,my);
    const double scale = Side / 2.0;
    double system[Terms][Terms+1] = {};
    for (int i=0; i<Size; ++i) {
        if (!board.marked[i]) continue;
        const double x = (i%Side-mx)/scale, y = (i/Side-my)/scale;
        // Fix the trace of the quadratic form at two, removing scale ambiguity.
        const double row[] = {x*x-y*y, 2*x*y, x, y, 1, -distance2(x,y)};
        for (int j=0; j<Terms; ++j)
            for (int k=0; k<=Terms; ++k) system[j][k] += row[j]*row[k];
    }
    if (!solve(system)) return Degenerate;
    const double a=system[0][Terms], b=system[1][Terms];
    const double d=system[2][Terms], e=system[3][Terms], f=system[4][Terms];
    const double spread=sqrt(distance2(a,b));
    if (spread >= 1 - Tolerance) return Degenerate;
    const double det=1-square(spread);
    const double x = (b*e-(1-a)*d)/(2*det);
    const double y = (b*d-(1+a)*e)/(2*det);
    const double level = -f-(x*d+y*e)/2;
    if (level <= Tolerance) return Degenerate;
    // Choose the longer equivalent eigenvector to avoid cancellation.
    const double vx = a>0 ? -b : spread-a;
    const double vy = a>0 ? spread+a : -b;
    const double length=sqrt(distance2(vx,vy));
    board.ux = length>Tolerance ? vx/length : 1;
    board.uy = length>Tolerance ? vy/length : 0;
    board.x = mx+scale*x;
    board.y = my+scale*y;
    board.r = scale*sqrt(level/(1-spread));
    board.minor = scale*sqrt(level/(1+spread));
    board.kind = Oval;
    return Success;
}
