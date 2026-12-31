#include "CInspectWnd.h"

// 0x004210d3 CInspectWnd_Deactivate
// thiscall, 0 stack params
// Calls AcceptInspectText, then loops 22 times deleting items at +0x140..+0x198


#include "CXWnd.h"

void CInspectWnd::Deactivate()   // 0x004210d3
{
    AcceptInspectText(); // 0x004211c1
    for (int i = 0; i < 22; i++) {
        if (Slots[i]) {
            operator delete(Slots[i]);  // 0x005c63b3
            Slots[i] = 0;
        }
    }
    Activated = 0;
    Show(0, 1); // 0x00572310
}
