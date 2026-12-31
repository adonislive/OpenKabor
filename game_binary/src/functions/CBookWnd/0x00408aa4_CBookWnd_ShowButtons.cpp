#include "CXWnd.h"
#include "CBookWnd.h"

// 0x00408aa4 CBookWnd_ShowButtons
void CBookWnd::ShowButtons()   // 0x00408aa4
{
    CXWnd* btn;
    btn = RightButton;
    if (btn)
    {
        btn->IsEnabled = 1;
        if (CurrentPage >= 98)
            goto hide_next;
        {
            CXStr* str = &PageStrings[CurrentPage + 2];
            int len;
            if (str->rep)
                len = *(int*)(str->rep + 8);   // the string's length (CXStr's rep +8)
            else
                len = 0;
            if (len)
                goto part2;
        }
    hide_next:
        btn = RightButton;
        btn->IsEnabled &= 0;
    }
part2:
    btn = LeftButton;
    if (btn)
    {
        btn->IsEnabled = 1;
        if (!CurrentPage)
        {
            btn = LeftButton;
            btn->IsEnabled &= 0;
        }
    }
}
