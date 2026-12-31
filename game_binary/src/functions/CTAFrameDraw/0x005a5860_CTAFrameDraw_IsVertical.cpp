// 0x005a5860 CTAFrameDraw::IsVertical (MMOBUGS): 1 when the frame has none of the corner / left / right pieces 9, 10, 11, 3, 4, 5
#include "CTAFrameDraw.h"

#pragma optimize("t", on)
// 0x005a5860
int CTAFrameDraw::IsVertical() const
{
    if (Pieces[9] || Pieces[10] || Pieces[11] || Pieces[3] || Pieces[4] || Pieces[5])
        return 0;
    return 1;
}
#pragma optimize("", on)
