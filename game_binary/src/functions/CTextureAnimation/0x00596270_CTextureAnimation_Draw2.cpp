extern "C" unsigned char g_0x00809d78[];   // container of the data around 0x00809d78
// 0x00596270 CTextureAnimation::Draw(CXPoint, CXRect, unsigned long, unsigned long): as Draw 0x00596140, into a rect of the current cell's own size at the point
#pragma optimize("t", on)

#include "CTextureAnimation.h"

void __cdecl WARNING_MESSAGE(const char* format, ...);   // definer's C++ declaration; 0x005a8e40

int CTextureAnimation::Draw(CXPoint pt, CXRect clip, unsigned long color, unsigned long flags) const   // 0x00596270
{
    if (Cells.count != 0 || Size.cx == 0 || Size.cy == 0) {
        int frameIdx = GetCurFrame();   // 0x00596060
        if (frameIdx < 0) {
            if (g_TextureAnimationDraw2Reported == 0) {   // 0x00809d79
                WARNING_MESSAGE("Empty TextureAnimation drawn\n");   // 0x005a8e40; 0x0062b4a0
            }
            g_TextureAnimationDraw2Reported = 1;   // 0x00809d79
        } else {
            STextureAnimationFrame* frame;
            if (frameIdx < Cells.count && Cells.data != 0) {
                frame = &Cells.data[frameIdx];
            } else {
                frame = Cells.data;
            }
            CXRect rc = frame->Piece.Rect;
            CXSize sz(rc.right - rc.left, rc.bottom - rc.top);
            CXRect destRect;
            destRect.left = pt.x;
            destRect.top = pt.y;
            destRect.right = pt.x + sz.cx;
            destRect.bottom = pt.y + sz.cy;
            if (Grid == 0) {
                return frame->Piece.Draw(destRect, clip, color, flags);   // 0x005a9070
            }
            if (GridCell != -1) {
                return frame->Piece.Draw(TexRect, destRect, clip, color, flags);   // 0x005a90f0
            }
        }
    }
    return 0;
}
#pragma optimize("", on)
