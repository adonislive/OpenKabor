#include "CGiveWnd.h"

// 0x0041ec8e CGiveWnd_Activate
#include "CXWnd.h"
namespace UdpLibrary {   // definer's declaration (?ProcessIcmpErrors@UdpManager@UdpLibrary@@QAEXXZ, 0x0043777e)
class UdpManager { public: void ProcessIcmpErrors(); };
}

void CGiveWnd::Activate()   // 0x0041ec8e
{
    ((UdpLibrary::UdpManager*)this)->ProcessIcmpErrors();   // 0x0043777e
    UpdateGiveDisplay(); // 0x0041edde
    Show(1, 1); // 0x00572310
    Activated = 1;
}
