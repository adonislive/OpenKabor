#include "EQGfx_Dx8.h"   // t3dDeferQuadC
// 0x00435804 CXWnd_DrawColoredRect
// Mac (__Z21CXWnd_DrawColoredRect6CXRectm) and PPC (CXWnd_DrawColoredRect__F6CXRectUlN): a free function, as ours is;
// MMOBUGS's eqgame.h:404 gives this address as CXWnd__DrawColoredRect1. The file was DrawColoredRect1 (a test file
// for #101). One of the Suite_EQ module's free functions.
extern "C" unsigned int __cdecl ToVertexColor(int);   // 0x004357e0


int __cdecl CXWnd_DrawColoredRect(int x, int y, int width, int height, int colorIndex)   // 0x00435804
{
    struct { float rectHeight; float rectWidth; union { int i; float f; } xSlot; } loc;
    unsigned int colors[4];
    float verts[12];

    loc.xSlot.i = height - y;
    loc.rectHeight = (float)loc.xSlot.i;
    loc.xSlot.i = width - x;
    loc.rectWidth = (float)loc.xSlot.i;
    loc.xSlot.f = (float)x - 0.5f;   // 0x005e60ec
    *(float*)&height = (float)y - 0.5f;   // 0x005e60ec

    unsigned int color = ToVertexColor(colorIndex);   // 0x004357e0

    float xLeft = loc.xSlot.f;
    verts[0] = xLeft;
    verts[1] = *(float*)&height;
    verts[2] = 1.0f;
    float xr = loc.rectWidth;
    xr += xLeft;
    verts[3] = xr;
    verts[4] = *(float*)&height;
    verts[5] = 1.0f;
    verts[6] = xr;
    float yb = loc.rectHeight;
    yb += *(float*)&height;
    verts[7] = yb;
    verts[8] = 1.0f;
    verts[9] = xLeft;
    verts[10] = yb;
    verts[11] = 1.0f;

    colors[0] = color;
    colors[1] = color;
    colors[2] = color;
    colors[3] = color;

    t3dDeferQuadC(verts, colors);   // 0x007f9904

    return 0;
}
