#pragma once

// Coordinates are in grid steps. The origin is the upper left dot.
enum Shape { Empty, Preview, Raster, Circle, Oval };
enum FitResult { Success, TooFew, Degenerate };
extern "C" {
    int side();
    int selected(int index);
    int count();
    int shape();
    double centerX();
    double centerY();
    double radius();
    double inner();
    double outer();
    void clearGrid();
    void beginDrag(double x, double y);
    void drag(double x, double y);
    void release(double x, double y);
    void toggle(double x, double y);
    int fitCircle();
    int fitEllipse();
    double minorAxis();
    double axisX();
    double axisY();
}
