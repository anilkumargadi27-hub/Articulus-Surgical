#include "../src/geometry.h"
#include <cassert>
#include <cmath>
#include <cstdio>

static bool close(double a,double b) { return std::abs(a-b)<1e-8; }
int main() {
    clearGrid();
    assert(side()==20 && count()==0 && shape()==Empty);
    for (int i=0;i<400;++i) assert(!selected(i));
    beginDrag(5.25, 7.75);
    drag(8.25,11.75);
    assert(shape()==Preview && radius()==5 && centerX()==5.25 && centerY()==7.75);
    release(7.25,7.75);
    assert(shape()==Raster && radius()==2 && count()>0);
    assert(selected(7*20+7) && !selected(8*20+5));
    assert(inner()<=2 && outer()>=2);
    beginDrag(10,10);
    assert(count()==0 && shape()==Preview);
    release(11,10);
    assert(count()==8 && inner()==1 && close(outer(),std::sqrt(2.0)));
    beginDrag(0.5,0.5);
    release(0.5,0.5);
    assert(count()==4);
    beginDrag(0,0);
    release(100,100);
    assert(count()==0);
    std::puts("PASS grid, unsnapped drag, cell ties, bounds, reset and clipping");
    clearGrid();
    toggle(0.5,0.5);
    assert(!count() && fitCircle()==TooFew);
    toggle(2,2);
    toggle(2,2);
    assert(!count());
    toggle(0,0); toggle(1,1);
    assert(fitCircle()==TooFew);
    toggle(2,2);
    assert(fitCircle()==Degenerate && shape()==Empty);
    clearGrid();
    toggle(6,10); toggle(14,10); toggle(10,6); toggle(10,14);
    assert(fitCircle()==Success && shape()==Circle);
    assert(close(centerX(),10) && close(centerY(),10) && close(radius(),4));
    toggle(10,15); toggle(10,5);
    assert(shape()==Empty && fitCircle()==Success && close(radius(),std::sqrt(19.0)));
    clearGrid();
    assert(count()==0 && shape()==Empty);
    std::puts("PASS toggle, invalid fits, exact and noisy circle, clear");
}
