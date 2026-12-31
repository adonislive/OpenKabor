#include "CXWnd.h"
#include "CButtonWnd.h"
#include <time.h>  // ctime (the real C runtime header)
#include "CSoulmarkWnd.h"
// 0x00433afb CSoulmarkWnd_FillFields
// Mac (__ZN12CSoulmarkWnd10FillFieldsEv), PPC (FillFields__12CSoulmarkWndFv) and MMOBUGS's list (EQClasses.h:4119,
// EQClasses.cpp:2642); ours: UpdateSoulmarkDetails. It fills the fields from the mark selected in List and enables
// Remove and Edit for it. Caller: WndNotification 0x00433719.


#include "CListWnd.h"
#include "CStmlWnd.h"
struct CStmlWnd;
struct CButtonWnd;
struct CListWnd;

#include "CXStr.h"
typedef CXStr CXStr_arg;



#include "StringTable.h"








#pragma optimize("y", off)
void CSoulmarkWnd::FillFields()   // 0x00433afb
{
    int sel = List->GetCurSel(); // 0x00578e40
    if (sel != -1) {
        int idx = List->GetItemData(sel); // 0x00578e80
        sMark* mark = &Marks[idx];
        char flag = (mark->category != 0);

        CButtonWnd* btn1 = (CButtonWnd*)Remove;
        btn1->IsEnabled = flag;
        char flag2 = (mark->category != 0);
        CButtonWnd* btn2 = (CButtonWnd*)Edit;
        btn2->IsEnabled = flag2;

        if (mark->category != 0) {
            Name->SetWindowTextA(CXStr_arg(mark->Name));
            ID->SetWindowTextA(CXStr_arg(mark->stationNum));
            GM->SetWindowTextA(CXStr_arg(mark->gmName));
            GMID->SetWindowTextA(CXStr_arg(mark->gmstationNum));
            Date->SetWindowTextA(CXStr_arg(ctime((const time_t *)(&mark->timeStamp))));  // 0x005c788d

            CXStr result("<C ");   // 0x005fe5f0
            int color = (mark->category == 2) ? 0xffff0000 : 0xff00ff00;
            result += CStmlWnd::MakeStmlColorTag(color);   // 0x00581440
            result += "> (";   // 0x005fe5ec
            result += (char*)(int*)g_pStringTable->getString((mark->category == 2) + STR_PRAISE_COMMAND, 0); // STR_PRAISE_COMMAND, or STR_WARN_COMMAND (14145) for category 2; 0x007f9490; 0x00550efe
            result += ") ";   // 0x005fe5e8
            result += mark->text;
            result += " </C> ";   // 0x005fe5e0

            MarkText->SetSTMLText(result, 1, 0); // 0x00588e50
        }
    }
}
#pragma optimize("y", on)
