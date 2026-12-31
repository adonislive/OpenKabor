#include "CSoulmarkWnd.h"
#include "CEditWnd.h"
extern int g_0x005fe5bc; // "ID"
#include "CListWnd.h"
#include "CEditBaseWnd.h"
// 0x00433258 CSoulmarkWnd::CSoulmarkWnd
// Twin: CSelectorWnd 0x00431f37 (0x0056e1e0 CSidlScreenWnd::CSidlScreenWnd (4-arg) ctor pattern)



#include "CXStr.h"

#include "CSidlScreenWnd.h"




// 0x00433258 CSoulmarkWnd::CSoulmarkWnd
CSoulmarkWnd::CSoulmarkWnd(int* parent)
    : CSidlScreenWnd((CXWnd*)parent, CXStr("SoulmarkWnd"), -1, 0)   // 0x005fe5c8
{
    if (SidlPiece) {
        CreateChildren();
        Activated = 0;
        Name      = (CXWnd*)GetChildItem(CXStr("Name"));   // 0x005fe5c0
        ID        = (CXWnd*)GetChildItem(CXStr((const char*)&g_0x005fe5bc));
        GM        = (CXWnd*)GetChildItem(CXStr("GM"));   // 0x005fe5b8
        GMID      = (CXWnd*)GetChildItem(CXStr("GMID"));   // 0x005fe5b0
        Date      = (CXWnd*)GetChildItem(CXStr("Date"));   // 0x005fe5a8
        Remove    = (CXWnd*)GetChildItem(CXStr("Remove"));   // 0x005fe5a0
        Edit      = (CXWnd*)GetChildItem(CXStr("Edit"));   // 0x005fc230
        WarnButton      = (CXWnd*)GetChildItem(CXStr("Warn"));   // 0x005fe598
        PraiseButton    = (CXWnd*)GetChildItem(CXStr("Praise"));   // 0x005fe590
        Done      = (CXWnd*)GetChildItem(CXStr("Done"));   // 0x005fe588
        MarkText  = (CStmlWnd*)GetChildItem(CXStr("MarkText"));   // 0x005fe57c
        MarkInput = (CEditWnd*)GetChildItem(CXStr("MarkInput"));   // 0x005fe570
        if (MarkInput) {
            MarkInput->SetMaxChars(0xfa); // 0x0040401c
        }
        List = (CListWnd*)GetChildItem(CXStr("List"));   // 0x005fe568
        if (List) {
            List->SetColors(-1, 0xffffff00, 0xff808080); // 0x0057c7b0
            List->SetColumnJustification(0, 0); // 0x005792d0
            List->SetColumnJustification(1, 0); // 0x005792d0
            List->HeaderTextColor = 0xff8aa3ff;
        }
        NameBuffer[0] = 0;
        PidBuffer[0] = 0;
    }
}
