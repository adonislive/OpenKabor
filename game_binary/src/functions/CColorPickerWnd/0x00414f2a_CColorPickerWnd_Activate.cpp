#include "CColorPickerWnd.h"

// 0x00414f2a CColorPickerWnd_Activate
// thiscall, 2 stack params (RET 8), ESI=this
// LEA EAX hoisted for field_140 reuse, AND [EAX],0 zeroing
// SetCurrentcolor = thiscall member, CXWnd_Show = thiscall member
#pragma optimize("s", on)

#include "CXWnd.h"

void CColorPickerWnd::Activate(int callerWindowPtr, int initialColor)   // 0x00414f2a
{
    if ((int)CallerWnd != 0) {
        CallerWnd = 0;
    }
    if (callerWindowPtr != 0) {
        CallerWnd = (CXWnd*)callerWindowPtr;
        SetCurrentcolor(initialColor); // 0x00414f87
        Activated = 1;
        Show(1, 1); // 0x00572310
    }
}
