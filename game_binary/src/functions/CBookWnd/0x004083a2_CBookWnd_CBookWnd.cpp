#include "CBookWnd.h"
namespace UdpLibrary {   // definer's declaration (?ProcessIcmpErrors@UdpManager@UdpLibrary@@QAEXXZ, 0x0043777e: the folded empty member)
class UdpManager { public: void ProcessIcmpErrors(); };
}
#include "CEditWnd.h"
// 0x004083a2 CBookWnd_CBookWnd
// __thiscall, RET 4 (1 stack param = parent), this=ESI, returns this in EAX
// SEH __EH_prolog cookie 0x5d8602

extern "C" void CSidlScreenWnd();   // CSidlScreenWnd_CSidlScreenWnd


#include "CXStr.h"

#include "CSidlScreenWnd.h"
#include "CControlTemplate.h"



// 0x004083a2 CBookWnd::CBookWnd
CBookWnd::CBookWnd(int* parent)
    : CSidlScreenWnd((CXWnd*)parent, CXStr("BookWindow"))   // 0x005fc0c0
{
    if (SidlPiece) {
        WindowStyleFlags |= (((CControlTemplate*)SidlPiece)->Style) | 0x800;
        CreateChildren();
        Activated = 0;
        BookContent.BlankPreAllocate(0x800);
        RightButton = (CXWnd*)GetChildItem(CXStr("RightButton"));   // RightButton; 0x005fc0b4
        LeftButton = (CXWnd*)GetChildItem(CXStr("LeftButton"));   // LeftButton; 0x005fc0a8
        DoneButton = (CXWnd*)GetChildItem(CXStr((const char*)"DoneButton"));  // DoneButton; 0x005fb2f0
        Page0 = (CXWnd*)(CEditWnd*)(CEditWnd*)GetChildItem(CXStr("Page0"));  // Page0; 0x005fc0a0
        if ((CEditWnd*)Page0)
            ((CEditWnd*)Page0)->SetEditable(0); // 0x005a4560
        Page1 = (CXWnd*)(CEditWnd*)(CEditWnd*)GetChildItem(CXStr("Page1"));  // Page1; 0x005fc098
        if ((CEditWnd*)Page1)
            ((CEditWnd*)Page1)->SetEditable(0); // 0x005a4560
        LeftPageNumber = 0;
        RightPageNumber = 0;
        LeftPageNumber = (CStaticTextTemplate*)GetSidlPiece(CXStr("Page0Number"));   // Page0Number; 0x005fc08c
        RightPageNumber = (CStaticTextTemplate*)GetSidlPiece(CXStr("Page1Number"));   // Page1Number; 0x005fc080
        CurrentPage = 0;
        Unknown2EC = 0;
        int i = 0;
        int n = 100;
        do {
            PageStrings[i].BlankPreAllocate(0x800);
            i++;
        } while (--n);
        ((UdpLibrary::UdpManager*)this)->ProcessIcmpErrors();   /* 0x0043777e */
        BookTitle[0] = 0;
        LastBook = 0;
    }
}
