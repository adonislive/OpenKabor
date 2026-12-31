// 0x0059d320 ArrayClass2<CParamRGB>::GetElementRefIdx (our earlier name: ItemContainer_getElementAtIndex): the element at idx
#include "CParamRGB.h"   // the 0x30-byte element
#pragma optimize("t", on)

#include "ArrayClass2.h"   // the real array

template<> CParamRGB& ArrayClass2<CParamRGB>::GetElementRefIdx(int idx) const   // 0x0059d320
{
    int shifted = idx >> PageShift;
    unsigned int masked = PageMask & idx;
    return Pages[shifted][masked];
}
