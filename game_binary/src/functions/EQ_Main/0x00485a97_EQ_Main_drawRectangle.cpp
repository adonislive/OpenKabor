// 0x00485a97 EQ_Main_drawRectangle
// __stdcall, 1 stack param (RECT* rect). Draws 4 lines (rectangle outline)
// via EQGfx_Dx8_t3dDeferLine (g_0x007f98ec). Color 0xff000000 built byte-wise
// (c2.dll: OR for 0xff byte, MOV CL for zero bytes) in the reused param slot.
// The colour is the ARGB struct t3dDeferLine takes by value; VC6 pushes it before the
// vertex address (lea), as the original does.
#include "EQ_Main.h"
#include "EQGfx_Dx8.h"   // _imp__t3dDeferLine, ARGB
typedef void (__cdecl *DeferLineFn)(float* verts, ARGB color);
#pragma optimize("y", off)
void EQ_Main::drawRectangle(int* rect)   // 0x00485a97
{
    float verts[6];
    ARGB color;
    int top = rect[1];
    if (top > rect[3]) return;
    int right = rect[2];
    int left = rect[0];
    if (right < left) return;
    if (top < 0) return;
    if (left < 0) return;
    if (rect[3] < 0) return;
    if (right < 0) return;
    color.a = 0xff;
    color.r = 0;
    color.g = 0;
    color.b = 0;
    DeferLineFn deferLine = _imp__t3dDeferLine;  // 0x007f98ec
    verts[5] = 0.0f;
    verts[2] = 0.0f;
    verts[0] = (float)left;
    verts[1] = (float)top;
    verts[3] = (float)right;
    verts[4] = verts[1];
    deferLine(verts, color);
    verts[0] = (float)rect[2];
    verts[1] = (float)rect[1];
    verts[3] = verts[0];
    verts[4] = (float)rect[3];
    deferLine(verts, color);
    verts[0] = (float)rect[0];
    verts[1] = (float)rect[3];
    verts[3] = (float)rect[2];
    verts[4] = verts[1];
    deferLine(verts, color);
    verts[0] = (float)rect[0];
    verts[1] = (float)rect[1];
    verts[3] = verts[0];
    verts[4] = (float)rect[3];
    deferLine(verts, color);
}
#pragma optimize("", on)
