#include "CTargetWnd.h"

namespace UdpLibrary {   // definer's declaration (?ProcessIcmpErrors@UdpManager@UdpLibrary@@QAEXXZ, 0x0043777e: merged empty function)
class UdpManager { public: void ProcessIcmpErrors(); };
}

// 0x0043777f CTargetWnd::Activate
// Calls the empty function 0x0043777e, sets m_active=1, shows window
// Note: 38B in binary includes 10B linker thunks (auto-patched by verify)
#include "CXWnd.h"
void CTargetWnd::Activate()   // 0x0043777f
{
    ((UdpLibrary::UdpManager*)this)->ProcessIcmpErrors();   // 0x0043777e
    Activated = 1;
    ((CXWnd*)(this))->Show(1, 1); // 0x00572310
}
