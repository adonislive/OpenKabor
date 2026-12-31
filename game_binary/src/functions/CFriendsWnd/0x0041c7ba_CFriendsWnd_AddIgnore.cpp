#include "EQPlayer.h"
#include "CFriendsWnd.h"
#include "CEditWnd.h"
// 0x0041c7ba CFriendsWnd_AddIgnore

#include "CXWnd.h"
#include "CListWnd.h"

#include "CXStr.h"
extern "C" char g_0x0062ffe0[];   // 0x0062ffe0

void __cdecl do_ignore(EQPlayer* pc, char* playerName);   // definer's C++ declaration; 0x004fc7d6







inline int TextLen_ai(const CXStr& s) { return s.rep ? *(int*)(s.rep + 8) : 0; }   // the string's length (+8 in its rep), read inline
void CFriendsWnd::AddIgnore()   // 0x0041c7ba
{
    if (IgnoreList && IgnoreNameInput) {
        IgnoreList->SetCurSel(-1); // 0x00579af0
        CXStr str1 = IgnoreNameInput->GetWindowTextA();
        int len = str1.rep ? *(int*)(str1.rep + 8) : 0;
        if (len > 0) {
            char* name = str1.operator char*(); // 0x00577e80
            do_ignore(g_pSelf, name);   // 0x004fc7d6
            IgnoreNameInput->SetWindowTextA(g_0x0062ffe0);   // 0x0062ffe0
        }
        UpdateIgnoreList(); // 0x0041c5d6
        IgnoreList->SetFocus(); // 0x00572290
        if ((int)AddButton) {
            CXWnd* w;
            (w = AddButton)->IsEnabled = (TextLen_ai(IgnoreNameInput->GetWindowTextA()) != 0);   // the result is freed after the store
        }
    }
}
