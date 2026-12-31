#include "CCompassWnd.h"
// 0x0041554e CCompassWnd_CCompassWnd



#include "CXStr.h"

#include "CSidlScreenWnd.h"
namespace UdpLibrary {   // definer's declaration (?ProcessIcmpErrors@UdpManager@UdpLibrary@@QAEXXZ, 0x0043777e: the folded empty member)
class UdpManager { public: void ProcessIcmpErrors(); };
}


// 0x0041554e CCompassWnd_CCompassWnd
CCompassWnd::CCompassWnd(int* parent)
    : CSidlScreenWnd((CXWnd*)parent, CXStr("CompassWindow"), -1, 0)   // 0x005fc7b4
{
    if (SidlPiece) {
        CreateChildren();
        CompassStrip1 = (CScreenPieceTemplate*)GetSidlPiece(CXStr("CompassStrip1"));   // 0x005fc7a4
        CompassStrip2 = (CScreenPieceTemplate*)GetSidlPiece(CXStr("CompassStrip2"));   // 0x005fc794
        Activated = 0;
        ((UdpLibrary::UdpManager*)this)->ProcessIcmpErrors();   /* 0x0043777e */
        NeedleCurrent = 0;
        LastTime = 0;
        SenseHeadingTime = 0;
    }
}
