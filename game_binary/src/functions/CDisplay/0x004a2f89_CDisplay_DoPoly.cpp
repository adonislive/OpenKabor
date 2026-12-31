#include "CDisplay.h"
#include "EQGfx_Dx8.h"   // t3dDefer2DQuad
// 0x004a2f89 CDisplay_DoPoly

#pragma optimize("y", off)
// 0x004a2f89
void CDisplay::DoPoly(char red, char green, char blue, char blendMode, char unused, int* rect) {
    float verts[12];
    char* color = &red;
    color[3] = 0;
    int flags = 0x40000003;
    int* r = rect;
    float left = (float)r[0];
    verts[0] = left;
    float top = (float)r[1];
    verts[1] = top;
    float right = (float)r[2];
    *(float*)&rect = right;
    verts[3] = right;
    verts[4] = top;
    verts[6] = left;
    float bottom = (float)r[3];
    int rightBits = *(int*)&rect;
    *(int*)(verts + 9) = rightBits;
    color[2] = red;
    char g = green;
    verts[7] = bottom;
    color[1] = g;
    char b = blue;
    verts[10] = bottom;
    color[0] = b;
    switch ((unsigned char)blendMode) {
    case 0: return;
    case 1: flags = 0x41040003; break;
    case 2: flags = 0x41080003; break;
    case 3: flags = 0x410c0003; break;
    }
    t3dDefer2DQuad(flags, color, verts);   // 0x007f98e8
}
#pragma optimize("y", on)
