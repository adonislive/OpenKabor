#include "CColorPickerWnd.h"

// 0x00414f6a CColorPickerWnd_Deactivate
// thiscall, 0 stack params (RET), ECX=this throughout (no callee-save)
// XOR EDX,EDX zero cache (4 uses), LEA EAX for field_140 reuse
// Vtable entry - clears caller ptr, hides window
#pragma optimize("s", on)

#include "CXWnd.h"

void CColorPickerWnd::Deactivate()   // 0x00414f6a
{
    if ((int)CallerWnd != 0) {
        CallerWnd = 0;
    }
    Activated = 0;
    Show(0, 1); // 0x00572310
}
