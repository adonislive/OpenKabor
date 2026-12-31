
// 0x00571300 CXWnd::IsType -- Mac IsType(EWndRuntimeType) const, int for the type: whether type is in the window's RuntimeTypes (+0xAC).
// Was the stand-in CXWnd_IsType::IsType (packed view of +0xB0..+0xBC).
#include "CXWnd.h"

#pragma optimize("t", on)
bool CXWnd::IsType(int type) const   // 0x00571300
{
    int i = 0;
    int count = RuntimeTypes.PageTable.Count;
    while (i < count) {
        if (RuntimeTypes.PageTable.Pages[i >> RuntimeTypes.PageShift][RuntimeTypes.PageMask & i] == type)
            return true;
        i++;
    }
    return false;
}
#pragma optimize("", on)
