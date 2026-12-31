// 0x00404100 ArrayClass<STextureAnimationFrame>::operator=
#include "CXStr.h"   // first, before any optimize pragma (CXStr checklist item 15)
#include "CTextureAnimation.h"   // STextureAnimationFrame; ArrayClass.h declares the assignment
#pragma optimize("s", on)
// 0x00404100 is ArrayClass<STextureAnimationFrame>'s assignment (CTextureAnimation's Cells).
// Called by CTextureAnimation::operator= 0x00404079. Our earlier name: ArrayClass_404100::copyArrayData.
// Each frame is copied by STextureAnimationFrame::operator= 0x00404347.
template<> ArrayClass<STextureAnimationFrame>& ArrayClass<STextureAnimationFrame>::operator=(const ArrayClass<STextureAnimationFrame>& src)   // 0x00404100
{
    if (this != &src) {
        Reset();   // 0x0040422e ArrayClass<STextureAnimationFrame>::Reset
        if (src.count != 0) {
            AssureExact(src.count);   // 0x00404155 ArrayClass<STextureAnimationFrame>::AssureExact
            if (data != 0) {
                for (int i = 0; i < src.count; i++)
                    data[i] = src.data[i];   // 0x00404347 STextureAnimationFrame::operator=
            }
            count = src.count;
        }
    }
    return *this;
}
#pragma optimize("", on)
