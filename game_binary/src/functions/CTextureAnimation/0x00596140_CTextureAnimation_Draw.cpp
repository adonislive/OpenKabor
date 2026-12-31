extern "C" unsigned char g_0x00809d78[];   // container of the data around 0x00809d78

// 0x00596140 CTextureAnimation::Draw(CXRect, CXRect, unsigned long, unsigned long): draws the current cell's piece (a grid animation, its grid cell); with no cell, reports it once
#include "CTextureAnimation.h"
#pragma optimize("t", on)


void __cdecl WARNING_MESSAGE(const char* format, ...);   // definer's C++ declaration; 0x005a8e40

int CTextureAnimation::Draw(CXRect destRect, CXRect clipRect, unsigned long color, unsigned long flags) const   // 0x00596140
{
    if (Cells.count != 0 || Size.cx == 0 || Size.cy == 0) {
        int frameIdx = GetCurFrame(); // 0x00596060
        if (frameIdx < 0) {
            if (g_TextureAnimationDrawReported == 0) {   // 0x00809d78
                WARNING_MESSAGE("Empty TextureAnimation drawn\n");   // 0x005a8e40; 0x0062b4a0
            }
            g_TextureAnimationDrawReported = 1;   // 0x00809d78
        } else {
            STextureAnimationFrame* frame;
            if (frameIdx < Cells.count && Cells.data != 0) {
                frame = &Cells.data[frameIdx];
            } else {
                frame = Cells.data;
            }
            if (Grid == 0) {
                return frame->Piece.Draw(destRect, clipRect, color, flags);   // 0x005a9070
            }
            if (GridCell != -1) {
                return frame->Piece.Draw(TexRect, destRect, clipRect, color, flags);   // 0x005a90f0
            }
        }
    }
    return 0;
}
#pragma optimize("", on)
