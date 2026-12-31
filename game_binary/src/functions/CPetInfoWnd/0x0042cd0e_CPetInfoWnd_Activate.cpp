#include "CTradeWnd.h"
#include "CItemDisplayWnd.h"
#include "CCharacterSelect.h"
#include "EQPlayer.h"
#include "CPetInfoWnd.h"
#include "EQMisc.h"

// 0x0042cd0e CPetInfoWnd_Activate
#include "CXWnd.h"
namespace UdpLibrary {   // definer's declaration (?ProcessIcmpErrors@UdpManager@UdpLibrary@@QAEXXZ, 0x0043777e: the folded empty member)
class UdpManager { public: void ProcessIcmpErrors(); };
}
void CPetInfoWnd::Activate()   // 0x0042cd0e
{
    ((UdpLibrary::UdpManager*)this)->ProcessIcmpErrors();   /* 0x0043777e */
    Activated = 1;
    Update(); // 0x0042cd31
    ((CXWnd*)(this))->Show(1, 1); // 0x00572310
}
