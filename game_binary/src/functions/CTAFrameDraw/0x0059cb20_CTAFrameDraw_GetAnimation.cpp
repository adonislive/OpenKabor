#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)

// 0x0059cb20 CTAFrameDraw::GetAnimation
// (on the real class -- was the stand-in stub_0x0059cb20::g_0x0059cb20 with its own pad and int array)
#include "CTAFrameDraw.h"

CTextureAnimation* CTAFrameDraw::GetAnimation(int index) const { return Pieces[index]; }
