#include "CInspectWnd.h"
extern "C" int g_0x00799770; // language ID; C, decided for this address
#include "CEditWnd.h"
// 0x00420e01 CInspectWnd_CInspectWnd


#include "CXStr.h"


#include "CSidlScreenWnd.h"
#include "CControlTemplate.h"
#include "EQMisc.h"   // g_LocaleIndex


// 0x00420e01 CInspectWnd::CInspectWnd
CInspectWnd::CInspectWnd(int* parent)
    : CSidlScreenWnd((CXWnd*)parent, CXStr("InspectWnd"))
{
    Activated = 0;
    Init();   // 0x00420ee0
    if (SidlPiece) {
        WindowStyleFlags |= ((CControlTemplate*)SidlPiece)->Style;
        CreateChildren();
        Edit = (CEditWnd*)GetChildItem(CXStr("INSW_Edit"));
        if (Edit) {
            if (g_LocaleIndex == 0)
                Edit->SetMaxChars(0xfe); // 0x0040401c
            else
                Edit->SetMaxChars(0x54); // 0x0040401c
        }
        DoneButton = (CXWnd*)GetChildItem(CXStr("DoneButton"));
    }
}
