// 0x005a4fe0 CTAFrameDraw::GetHitTestRect (Mac, MMOBUGS): a piece's rect (GetPieceRect 0x005a5170) less the frame's overlaps
// (on the real class -- was local copies of CTAFrameDraw, with field_38..field_44 for the overlaps, and CXRect)
#include "CTAFrameDraw.h"

#pragma optimize("t", on)

CXRect CTAFrameDraw::GetHitTestRect(CXRect rect, int piece) const   // 0x005a4fe0
{
    int newtop;
    (this->*(CXRect* (CTAFrameDraw::*)(CXRect*, CXRect, int) const)&CTAFrameDraw::GetPieceRect)(&rect, rect, piece);   // 0x005a5170 (by-value return, called in its out-pointer form)

    switch (piece) {
        case 9:
            rect.right = rect.right - this->OverlapLeft;
            break;
        case 10:
            rect.right -= this->OverlapLeft;
            break;
        case 11:
            rect.right -= this->OverlapLeft;
            break;
        case 3:
            rect.left = rect.left + this->OverlapRight;
            break;
        case 4:
            rect.left += this->OverlapRight;
            break;
        case 5:
            rect.left += this->OverlapRight;
            break;
        case 1:
            rect.bottom -= this->OverlapTop;
            break;
        case 0:
            rect.bottom = rect.bottom - this->OverlapTop;
            break;
        case 2:
            rect.bottom -= this->OverlapTop;
            break;
        case 7:
            rect.top += this->OverlapBottom;
            break;
        case 6:
            rect.top += this->OverlapBottom;
            break;
        case 8:
            rect.top += this->OverlapBottom;
            break;
        case 12:
            rect.right -= this->OverlapLeft;
            rect.bottom -= this->OverlapTop;
            rect.left += this->OverlapRight;
            rect.top += this->OverlapBottom;
            break;
    }

    return rect;
}
