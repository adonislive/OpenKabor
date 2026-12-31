#include "CButtonWnd.h"
#include "EQPlayer.h"
#include <stdio.h>  // sprintf (the real C runtime header)
#include "CSidlScreenWnd.h"
#include "CLoadskinWnd.h"
// 0x00426032 CLoadskinWnd_WndNotification
// __thiscall, RET 12 (3 stack params), EBP frame, SEH (__EH_prolog 0x5d93a8)
// this=ESI, zero cache=EBX

extern "C" int g_0x0062ffe0;            // ""
void __cdecl do_loadskin(EQPlayer* unused_param, char* command_string);   // definer's C++ declaration; 0x004f8655

#include "CXStr.h"
#include "CListWnd.h"






int CLoadskinWnd::WndNotification(CXWnd* sender, unsigned int msg, void* data)   // 0x00426032
{
    CXStr selectedText((const char*)&g_0x0062ffe0);
    if (SkinList != 0) {
        int cur = SkinList->GetCurSel();
        if (cur != -1) {
            selectedText = SkinList->GetItemText(cur, 0);
        }
    }
    if ((*(unsigned int*)&msg) == 1) {
        if (sender == SkinList) {
            CButtonWnd* loadBtn = LoadButton;
            if (loadBtn) loadBtn->IsEnabled = 1;
            return 0;
        }
        if (sender == LoadButton) {
            CButtonWnd* iniBtn = INIButton;
            char temp = 0;
            if (iniBtn) temp = iniBtn->Checked;
            char c;
            switch (temp != 0) {
                case 0: c = '0'; break;
                default: c = '1'; break;
            }
            char buf[0x200];
            sprintf(buf, "%s %c",selectedText.rep, c);  // 0x005c5f6c; 0x005fd4c0
            do_loadskin(g_pSelf, buf);   // 0x004f8655
            return 1;
        }
    }
    return CSidlScreenWnd::WndNotification(sender, (*(unsigned int*)&msg), data); // 0x0056e920
}
