#define NOMINMAX
#include <windows.h>
#include <windowsx.h>
#include "geometry.h"
#include <math.h>

namespace {
#ifdef FIT_POINTS
const bool fitting = true;
const char title[] = "Locus | Click points, G circle, E ellipse, C clear";
#else
const bool fitting = false;
const char title[] = "Locus | Drag to rasterize a circle";
#endif

struct View {
    double step, left, top;
    explicit View(HWND window) {
        RECT r;
        GetClientRect(window, &r);
        step = double(r.right < r.bottom ? r.right : r.bottom) / (side()+1);
        if (step <= 0) step = 1;
        left = (r.right-step*(side()-1))/2;
        top = (r.bottom-step*(side()-1))/2;
    }
    int x(double column) const { return int(left + column*step + 0.5); }
    int y(double row) const { return int(top + row*step + 0.5); }
};

void ring(HDC dc, const View& view, double radiusUnits, COLORREF color, int width) {
    HPEN pen = CreatePen(PS_SOLID, width, color);
    HGDIOBJ prev = SelectObject(dc,pen);
    Ellipse(dc,view.x(centerX()-radiusUnits),view.y(centerY()-radiusUnits),
            view.x(centerX()+radiusUnits)+1,view.y(centerY()+radiusUnits)+1);
    SelectObject(dc,prev);
    DeleteObject(pen);
}

void drawEllipse(HDC dc, const View& view, COLORREF color) {
    const int slices = 256;
    POINT path[slices+1];
    for (int i=0; i<=slices; ++i) {
        const double t=2*acos(-1.0)*i/slices;
        const double u=radius()*cos(t), v=minorAxis()*sin(t);
        path[i].x=view.x(centerX()+u*axisX()-v*axisY());
        path[i].y=view.y(centerY()+u*axisY()+v*axisX());
    }
    HPEN pen=CreatePen(PS_SOLID,3,color);
    HGDIOBJ old=SelectObject(dc,pen);
    Polyline(dc,path,slices+1);
    SelectObject(dc,old);
    DeleteObject(pen);
}

void draw(HWND window, const View& view) {
    PAINTSTRUCT paint;
    HDC surface = BeginPaint(window,&paint);
    RECT area;
    GetClientRect(window,&area);
    HDC dc = CreateCompatibleDC(surface);
    HBITMAP frame = CreateCompatibleBitmap(surface,area.right,area.bottom);
    HGDIOBJ old = SelectObject(dc,frame);
    FillRect(dc,&area,(HBRUSH)GetStockObject(WHITE_BRUSH));
    const COLORREF blue = RGB(32,82,219), red = RGB(221,48,56);
    SelectObject(dc,GetStockObject(NULL_PEN));
    SelectObject(dc,GetStockObject(DC_BRUSH));
    const int d = 1 + int(view.step*0.17);
    for (int i=0;i<side()*side();++i) {
        const int x = view.x(i%side()), y = view.y(i/side());
        SetDCBrushColor(dc,selected(i) ? blue : RGB(149,158,171));
        Ellipse(dc,x-d,y-d,x+d+1,y+d+1);
    }
    SelectObject(dc,GetStockObject(NULL_BRUSH));
    if (shape()==Oval) drawEllipse(dc,view,blue);
    else if (shape()!=Empty) ring(dc,view,radius(),blue,shape()==Preview ? 1 : 4);
    if (shape()==Raster && count()) {
        ring(dc,view,inner(),red,1);
        ring(dc,view,outer(),red,1);
    }
    BitBlt(surface,0,0,area.right,area.bottom,dc,0,0,SRCCOPY);
    SelectObject(dc,old);
    DeleteObject(frame);
    DeleteDC(dc);
    EndPaint(window,&paint);
}

LRESULT CALLBACK events(HWND window,UINT event,WPARAM key,LPARAM data) {
    const View view(window);
    const double x=(GET_X_LPARAM(data)-view.left)/view.step;
    const double y=(GET_Y_LPARAM(data)-view.top)/view.step;
    switch (event) {
    case WM_PAINT: draw(window,view); return 0;
    case WM_LBUTTONDOWN:
        SetWindowTextA(window,title);
        if (fitting) toggle(x,y);
        else { SetCapture(window); beginDrag(x,y); }
        break;
    case WM_MOUSEMOVE:
        if (shape()!=Preview) return 0;
        drag(x,y);
        break;
    case WM_LBUTTONUP:
        if (shape()!=Preview) return 0;
        release(x,y);
        ReleaseCapture();
        break;
    case WM_CAPTURECHANGED:
        if (shape()==Preview) clearGrid();
        break;
    case WM_KEYDOWN:
        if (key==VK_ESCAPE) { DestroyWindow(window); return 0; }
        if (key=='C') { clearGrid(); ReleaseCapture(); SetWindowTextA(window,title); }
        if (fitting && key=='E')
            SetWindowTextA(window,fitEllipse()==Success ? title : "Select five or more points around an ellipse");
        if (fitting && key=='G')
            SetWindowTextA(window,fitCircle()==Success ? title : "Select three or more non-collinear points");
        break;
    case WM_DESTROY: PostQuitMessage(0); return 0;
    default: return DefWindowProcA(window,event,key,data);
    }
    InvalidateRect(window,NULL,FALSE);
    return 0;
}
}

int WINAPI WinMain(HINSTANCE app,HINSTANCE,LPSTR,int show) {
    WNDCLASSA wc = {};
    wc.hInstance = app;
    wc.lpfnWndProc = events;
    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.lpszClassName = "Locus";
    wc.hCursor = LoadCursorA(NULL,MAKEINTRESOURCEA(32515));
    if (!RegisterClassA(&wc)) return 1;
    HWND window = CreateWindowA("Locus",title,WS_OVERLAPPEDWINDOW,CW_USEDEFAULT,
        CW_USEDEFAULT,700,740,NULL,NULL,app,NULL);
    if (!window) return 1;
    ShowWindow(window,show);
    MSG msg;
    while (GetMessageA(&msg,NULL,0,0)>0) {
        TranslateMessage(&msg);
        DispatchMessageA(&msg);
    }
    return 0;
}
