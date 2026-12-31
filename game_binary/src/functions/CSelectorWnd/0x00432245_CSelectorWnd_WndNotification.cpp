#include "CSidlScreenWnd.h"
#include "CSelectorWnd.h"
// 0x00432245 CSelectorWnd::WndNotification
// __thiscall, this=ESI, 3 stack args (sender, msg, data), RET 0xc
// Virtual override — vtable slot at 0x005e69b0

int ExecuteCmd(int nCmd, int Down, int keyId);  // ExecuteCmd -- the definer's C++ declaration; 0x0054050c




int CSelectorWnd::WndNotification(CXWnd* sender, unsigned int msg, void* data)   // 0x00432245
{
    if (msg == 1) {
        for (int i = 0; i < 9; i++) {
            if ((int)sender == (int)ToggleButton[i]) {
                int action = KeyIndices[i];
                if (action != -1) {
                    ExecuteCmd(action, 1, 0);   // 0x0054050c
                }
                BringToFront(1); // 0x00573a80
                return 0;
            }
        }
    }
    return ((CSidlScreenWnd*)(this))->CSidlScreenWnd::WndNotification(sender, msg, data); // 0x0056e920
}
