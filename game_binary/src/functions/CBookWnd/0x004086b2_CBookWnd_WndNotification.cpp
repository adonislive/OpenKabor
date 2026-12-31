#include "CBookWnd.h"

// 0x004086b2 CBookWnd_WndNotification
// __thiscall, RET 0 (vararg-like or no params), msg==1 branch tree
// Calls v34() vtable, DisplayText, ShowButtons, then forwards to base WndNotification


#include "CSidlScreenWnd.h"
int CBookWnd::WndNotification(CXWnd* sender, unsigned int msg, void* data)   // 0x004086b2
{
    if (msg == 1)
    {
        if (((void*)sender) == (void*)DoneButton)
        {
            Deactivate();
        }
        else if (((void*)sender) == (void*)RightButton)
        {
            CurrentPage += 2;
            DisplayText(); // 0x00408719
            ShowButtons(); // 0x00408aa4
            return 1;
        }
        else if (((void*)sender) == (void*)LeftButton)
        {
            CurrentPage -= 2;
            DisplayText(); // 0x00408719
            ShowButtons(); // 0x00408aa4
            return 1;
        }
    }
    return CSidlScreenWnd::WndNotification((CXWnd*)(((void*)sender)), msg, data); // 0x0056e920
}
