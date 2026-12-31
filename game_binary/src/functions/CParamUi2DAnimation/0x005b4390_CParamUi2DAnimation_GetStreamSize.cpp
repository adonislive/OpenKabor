#include "CParamClass.h"
#include "ArrayClass2.h"

// 0x005b4390 CParamUi2DAnimation::GetStreamSize (Mac, MMOBUGS EQClasses.h:3615): the bytes the class takes in a stream: CParamClass's
// (0x005b25a0) + 15 (the three flags, CellWidth, CellHeight, the frame count) + each frame's size

#pragma optimize("t", on)

#include "CParamUi2DAnimation.h"
int CParamUi2DAnimation::GetStreamSize()   // 0x005b4390
{
    int total = CParamClass::GetStreamSize() + 0xf; // 0x005b25a0
    int i = 0;
    if (Frames.Count > 0) {
        do {
            CParamFrame* obj = &Frames.Pages[i >> Frames.PageShift][i & Frames.PageMask];
            total += obj->GetStreamSize();
            i++;
        } while (i < Frames.Count);
    }
    return total;
}
