// 0x005a5820 CTAFrameDraw::IsHorizontal (MMOBUGS): 1 when the frame has none of the corner / top / bottom pieces 0, 1, 2, 6, 7, 8
#include "CTAFrameDraw.h"

#pragma optimize("t", on)
// 0x005a5820
int CTAFrameDraw::IsHorizontal() const
{
    if (Pieces[0] || Pieces[1] || Pieces[2] || Pieces[8] || Pieces[7] || Pieces[6])
        return 0;
    return 1;
}
#pragma optimize("", on)
