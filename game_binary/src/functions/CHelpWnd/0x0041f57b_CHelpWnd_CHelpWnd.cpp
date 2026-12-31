#include "CHelpWnd.h"
#include "CStmlWnd.h"
// v6: Treat m_field_144 as CXStr (gives state=1 from member destructor)


#include "CXStr.h"

#include "CSidlScreenWnd.h"
#include "CControlTemplate.h"
namespace UdpLibrary {   // definer's declaration (?ProcessIcmpErrors@UdpManager@UdpLibrary@@QAEXXZ, 0x0043777e: the folded empty member)
class UdpManager { public: void ProcessIcmpErrors(); };
}


// 0x0041f57b CHelpWnd_CHelpWnd
CHelpWnd::CHelpWnd(int* parent)
    : CSidlScreenWnd((CXWnd*)parent, CXStr("HelpWindow"), -1, 0)   // 0x005fd24c
{
    if (SidlPiece) {
        WindowStyleFlags |= ((CControlTemplate*)SidlPiece)->Style | 0x800;
        CreateChildren();
        Activated = 0;
        Display  = (CStmlWnd*)GetChildItem(CXStr((const char*)"Display"));  // 0x005fd244
        BackButton  = (CXWnd*)GetChildItem(CXStr((const char*)"BackButton"));  // 0x005fd238
        Contents = (CXWnd*)GetChildItem(CXStr("Contents"));   // 0x005fd22c
        if ((int)BackButton) BackButton->IsEnabled = 0;
        SzFile = 0;
        LastUpdateTime = 0;
        ((UdpLibrary::UdpManager*)this)->ProcessIcmpErrors();   /* 0x0043777e */
    }
}
