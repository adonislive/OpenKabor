#include "CBugReportWnd.h"
// 0x00409cf3 CBugReportWnd::Deactivate
// thiscall, this=ESI (callee-saved, survives Show call), 0 stack params
// push esi; push 1; mov esi,ecx; push 0; call Show; and byte [esi+0x180],0; pop esi; ret
// Twin: CColorPickerWnd_Deactivate (0x00414f6a)

#include "CXWnd.h"

void CBugReportWnd::Deactivate()   // 0x00409cf3
{
    Show(0, 1); // 0x00572310
    Activated = 0;
}
