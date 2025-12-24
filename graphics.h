#ifndef GRAPHICS_H
#define GRAPHICS_H

// EasyX Graphics Library Stub for MinGW compilation
// This is a minimal stub to allow compilation without the full EasyX library

#include <windows.h>
#include <stdint.h>

// Color definition
typedef uint32_t COLORREF;

// Mouse message structure
struct MOUSEMSG {
    uint16_t uMsg;
    int x;
    int y;
    uint8_t mkCtrl;
};

// Key codes
#define VK_RETURN 0x0D
#define VK_ESCAPE 0x1B
#define VK_LEFT 0x25
#define VK_RIGHT 0x27
#define VK_UP 0x26
#define VK_DOWN 0x28

// Basic function declarations (stubs)
inline void initgraph(int width, int height, int flag = 0) {}
inline void closegraph() {}
inline void cleardevice() {}
inline void setcolor(COLORREF color) {}
inline void setfillcolor(COLORREF color) {}
inline void setbkcolor(COLORREF color) {}
inline void rectangle(int left, int top, int right, int bottom) {}
inline void fillrectangle(int left, int top, int right, int bottom) {}
inline void circle(int x, int y, int radius) {}
inline void fillcircle(int x, int y, int radius) {}
inline void line(int x1, int y1, int x2, int y2) {}
inline void outtextxy(int x, int y, const char* str) {}
inline int getwidth() { return 1500; }
inline int getheight() { return 900; }
inline HWND GetHWnd() { return NULL; }

// Mouse and input functions
inline bool ismouseclick() { return false; }
inline MOUSEMSG getmousemsg() { MOUSEMSG msg = {0}; return msg; }
inline bool kbhit() { return false; }

// RGB color macro
#define RGB(r, g, b) ((COLORREF)((b << 16) | (g << 8) | r))

#endif // GRAPHICS_H
