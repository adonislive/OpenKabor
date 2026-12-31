#include "CSocialEditWnd.h"
// 0x00432e9d CSocialEditWnd_WndNotification (95B original)
// __thiscall (this in ECX), RET 0xc -> 3 stack args (sender, msg, data).



#include "CSidlScreenWnd.h"
int CSocialEditWnd::WndNotification(CXWnd* sender, unsigned int msg, void* data)   // 0x00432e9d
{
    if (msg == 1) {
        if ((int)sender == (int)AcceptButton) { ClickedAccept(); return 0; } // 0x00432efc
        if ((int)sender == (int)ClearButton) { ClickedClear(); return 0; } // 0x00433044
        if ((int)sender != 0) {
            for (int i = 0; i < 20; i++) {
                if ((int)TCButton[i] == (int)sender) { ClickedTextColorButton(i); return 0; } // 0x004330a4
            }
        }
    }
    return ((CSidlScreenWnd*)(this))->CSidlScreenWnd::WndNotification(sender, msg, data); // 0x0056e920
}
