
// 0x00437b5f CTextEntryWnd::WndNotification

#include "CTextEntryWnd.h"
#include "CEditWnd.h"
#include "CButtonWnd.h"


#include "CSidlScreenWnd.h"
// 0x00437b5f
int CTextEntryWnd::WndNotification(CXWnd* sender, unsigned int msg, void* data)   // 0x00437b5f, vtable slot 33
{
    if (msg == 0xd) {
        if (sender == Entry) {
            UpdateButtons();   // UpdateButtons 0x00437b05
            return 0;
        }
    }
    else if (msg == 6) {
        if (sender == Entry) {
            if (OK == 0) return 0;
            if (OK->IsEnabled == 0) return 0;
            Callback(1);   // Callback 0x00437a7f
            return 0;
        }
    }
    else if (msg == 1) {
        if (sender == (CXWnd*)OK) {
            Callback(1);   // Callback 0x00437a7f
            return 0;
        }
        if (sender == (CXWnd*)Cancel) {
            Callback(0);   // Callback 0x00437a7f
            return 0;
        }
    }
    else if (msg == 9) {
        Callback(0);   // Callback 0x00437a7f
    }
    return ((CSidlScreenWnd*)(this))->CSidlScreenWnd::WndNotification(sender, msg, data); // 0x0056e920
}
