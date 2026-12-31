#include "CXWnd.h"
#include "CButtonWnd.h"
#include "CStmlWnd.h"
#include "CAAWnd.h"
#include "CListWnd.h"
// 0x00401000 CAAWnd_CAAWnd
// Twins: CTrainWnd::CTrainWnd, CContainerWnd::CContainerWnd, CFriendsWnd::CFriendsWnd
// __thiscall, RET 4 (1 stack param = parent), this=ESI, SEH frame, multi-CXStr temps + 5-list loop

#pragma optimize("s", on)

#include "Interlocked.h"

extern "C" void CSidlScreenWnd();   // CSidlScreenWnd_CSidlScreenWnd
extern "C" int  sprintf(char*, const char*, ...);


#include "CXStr.h"   // shared CXStr; this file also produces ~CXStr 0x00402247 (compiler_generated.txt)

#include "CSidlScreenWnd.h"



// 0x00401000 CAAWnd::CAAWnd
CAAWnd::CAAWnd(int* parent)
    : CSidlScreenWnd((CXWnd*)parent, CXStr("AAWindow"))   // 0x005fb33c
{
    // (the compiler's vptr store, ??_7CAAWnd 0x005e3430; was the raw number *(int*)this = 0x5e3430)
    if (SidlPiece) {
        WindowStyleFlags |= 0x800;
        CreateChildren();
        Activated = 0;
        NumGroups = 5;

        LessExpButton = (CXWnd*)GetChildItem(CXStr("LessExpButton"));   // 0x005fb32c
        MoreExpButton = (CXWnd*)GetChildItem(CXStr("MoreExpButton"));   // 0x005fb31c
        Timer   = (CXWnd*)GetChildItem(CXStr("Timer"));   // 0x005fb314

        TrainButton = (CButtonWnd*)GetChildItem(CXStr("TrainButton"));   // 0x005fb308
        if (TrainButton) TrainButton->IsEnabled = 0;

        HotButton = (CButtonWnd*)GetChildItem(CXStr("HotButton"));   // 0x005fb2fc
        if (HotButton) HotButton->IsEnabled = 0;

        DoneButton       = (CXWnd*)GetChildItem(CXStr((const char*)"DoneButton"));  // 0x005fb2f0
        Subwindows = (CXWnd*)GetChildItem(CXStr("Subwindows"));   // 0x005fb2e4

        if (NumGroups > 0) {
            int i = 1;
            int* plist = (int*)&Lists;   // one walker over Lists that also reaches Pages as plist[-5], on purpose (measured): Lists[i - 1] / Pages[i - 1] changes the code
            do {
                char buf[128];
                sprintf(buf, "List%d", i);   // 0x005fb2dc
                {
                    CXStr name(buf);
                    *plist = GetChildItem(name);
                    if (*plist) {
                        ((CListWnd*)*plist)->SetColors(-1, 0xffffff00, 0xff808080); // 0x0057c7b0
                        ((CListWnd*)*plist)->SetColumnJustification(0, 0); // 0x005792d0
                        ((CListWnd*)*plist)->SetColumnJustification(1, 1); // 0x005792d0
                        ((CListWnd*)*plist)->SetColumnJustification(2, 1); // 0x005792d0
                        ((CListWnd*)*plist)->HeaderTextColor = 0xff8aa3ff;
                        ((CListWnd*)*plist)->ColumnsSizable = 1;
                    }
                    name.PrintString("Page%d", i); // 0x00578110; 0x005fb2d4
                    plist[-5] = GetChildItem(name);
                }
                ++plist;
                ++i;
            } while (i - 1 < NumGroups);
        }

        Description = (CStmlWnd*)GetChildItem(CXStr("Description"));   // 0x005fb2c8
        TotalCount = (CStaticTextTemplate*)GetSidlPiece(CXStr("TotalCount"));   // 0x005fb2bc
        CurrentCount = (CStaticTextTemplate*)GetSidlPiece(CXStr("CurrentCount"));   // 0x005fb2ac
        ExpCount = (CStaticTextTemplate*)GetSidlPiece(CXStr("ExpCount"));   // 0x005fb2a0 (the literal, placed by data_order.txt)

        SelectedRow |= -1;
        Initialized = 0;
        SelectedTab = 0;
        Init();   // 0x00401bc3
    }
}
