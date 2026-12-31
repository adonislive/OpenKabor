#include <time.h>  // localtime (the real C runtime header)
#include <string.h>  // strncpy (the real C runtime header)
extern int g_0x005fe508[]; // monthName table
#include "CSoulmarkWnd.h"
#include "CListWnd.h"
// 0x00433536 CSoulmarkWnd_UpdateList
// Mac (__ZN12CSoulmarkWnd10UpdateListEv), PPC (UpdateList__12CSoulmarkWndFv) and MMOBUGS's list (EQClasses.h:4123,
// EQClasses.cpp:2630); ours: UpdateSoulmarkList. It refills List with one dated row per mark, red or green by its
// category. Caller: UpdateSoulmarks 0x004334bc.
// __thiscall, RET 0, EBP frame, SEH (__EH_prolog 0x5d9ac0)
// this=ESI, zero cache=EAX, do-while loop with CXStr local destructor


extern "C" char g_0x0062ffe0[];   // EmptyStringValue

#include "CXStr.h"

#define VF virtual void
#undef VF



void CSoulmarkWnd::UpdateList()   // 0x00433536
{
    List->ClearAllSel(); // 0x00579cc0
    List->DeleteAll();   // CListWnd vtable slot 69
    for (int counter = 0; counter < Count; counter++) {
        int t = Marks[counter].timeStamp;
        int* tm_p = ((int*)localtime((const time_t *)(&t)));  // 0x005c78a6
        CXStr str(g_0x0062ffe0);
        ((CXStr*)(&str))->PrintString("%s %d, %d", g_0x005fe508[tm_p[4]], tm_p[3], tm_p[5] + 0x76c); // 0x00578110; 0x005fe5d4
        int color = (Marks[counter].category == 2) ? 0xffff0000 : 0xff00ff00;
        int newRow = List->AddString(str, color, counter, 0); // 0x005797a0
        char buf[100];
        strncpy(buf, Marks[counter].text, 0x1e);  // 0x005c6f90
        buf[0x1e] = 0;
        List->SetItemText(newRow, 1, CXStr(buf)); // 0x00579dc0
    }
}
