#include "CContainerWnd.h"
// 0x0041f6d3 CContainerWnd_Activate
#include "CXWnd.h"
namespace UdpLibrary {   // definer's declaration (?ProcessIcmpErrors@UdpManager@UdpLibrary@@QAEXXZ, 0x0043777e)
class UdpManager { public: void ProcessIcmpErrors(); };
}
void CContainerWnd::Activate()   // 0x0041f6d3
{
    ((UdpLibrary::UdpManager*)this)->ProcessIcmpErrors();   // 0x0043777e
    ((CXWnd*)(this))->Show(1, 1); // 0x00572310
    Activated = 1;
}
