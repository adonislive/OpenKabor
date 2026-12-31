// 0x005a4e20 CTAFrameDraw::CTAFrameDraw(CXStr) (Mac, MMOBUGS): the name; the pieces and the rest zeroed
extern "C" void* memset(void*, int, unsigned int);
#pragma intrinsic(memset)
#include "CTAFrameDraw.h"
#pragma optimize("t", on)

CTAFrameDraw::CTAFrameDraw(CXStr name)   // 0x005a4e20
{
    Name = name;
    CTextureAnimation** p = Pieces;
    for (int i = 0; i < 13; ++i)
        p[i] = 0;
    OverlapTop = 0;
    OverlapLeft = 0;
    OverlapBottom = 0;
    OverlapRight = 0;
}
#pragma optimize("s", on)
