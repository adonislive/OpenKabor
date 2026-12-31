#include "CTradeWnd.h"
#include "CItemDisplayWnd.h"
#include "CCharacterSelect.h"
#include "EQPlayer.h"
#include "CCompassWnd.h"
#include "EQMisc.h"

// 0x0041562a CCompassWnd_Activate
#include "CXWnd.h"
namespace UdpLibrary {   // definer's declaration (?ProcessIcmpErrors@UdpManager@UdpLibrary@@QAEXXZ, 0x0043777e: the folded empty member)
class UdpManager { public: void ProcessIcmpErrors(); };
}
void CCompassWnd::Activate()   // 0x0041562a
{
    ((UdpLibrary::UdpManager*)this)->ProcessIcmpErrors();   /* 0x0043777e */
    Activated = 1;
    ((CXWnd*)(this))->Show(1, 1); // 0x00572310
    PickNewTarget(); // 0x004157ca
}
