#include "CListWnd.h"
#include "CSoulmarkWnd.h"
#include "CEditWnd.h"
#include "CStmlWnd.h"
// 0x00433cfb CSoulmarkWnd_Clear
// Apply Rule R4 from
//   - CXStr w/ ctor + EMPTY dtor (triggers lightweight stack tracking)
//   - Implicit const char* -> CXStr conversion at call site

extern "C" int g_0x0062ffe0;   // EmptyStringValue


#include "CXStr.h"

#include "CXWnd.h"



void CSoulmarkWnd::Clear()   // 0x00433cfb
{
    List->IsEnabled = 1;
    List->ClearAllSel(); // 0x00579cc0
    List->DeleteAll();   // slot 69
    Name->SetWindowTextA(NameBuffer);
    ID->SetWindowTextA(PidBuffer);
    GM->SetWindowTextA((const char*)&g_0x0062ffe0);
    GMID->SetWindowTextA((const char*)&g_0x0062ffe0);
    Date->SetWindowTextA((const char*)&g_0x0062ffe0);
    MarkText->SetSTMLText((const char*)&g_0x0062ffe0, 1, 0);
    MarkInput->SetWindowTextA((const char*)&g_0x0062ffe0);
    WarnButton->IsEnabled = 0;
    PraiseButton->IsEnabled = 0;
    Edit->IsEnabled = 0;
    Remove->IsEnabled = 0;
    Count = 0;
}
