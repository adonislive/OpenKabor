// 0x0040979c CTAFrameDraw::GetFrameSize
// (on the real class -- was the stand-in CTAFrameDraw_123::GetInnerSize(int* outArr), with its own CXRect_123;
// the CXSize return goes through the same hidden pointer, measured byte-identical)
// The frame's own size: what GetInnerRect takes off a 100 x 100 rect.
#include "CTAFrameDraw.h"
#include "CXSize.h"

// 0x0040979c
CXSize CTAFrameDraw::GetFrameSize() const
{
    CXRect r(0, 0, 100, 100);
    GetInnerRect(&r, r);   // 0x005a59a0
    return CXSize(r.left - r.right + 100, r.top - r.bottom + 100);
}
