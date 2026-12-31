#include "CBazaarSearchWnd.h"
#include "EQMisc.h"   // g_bNewUI

// 0x004ff4b0 /bazaar

extern "C" unsigned char g_0x008092d8;

class EQPlayer;   // Mac / PPC parameter type of do_bazaar
// 0x004ff4b0
void do_bazaar(EQPlayer* arg1, char*)
{
    if (arg1 && g_bNewUI && !g_pBazaarSearchWnd->Activated) {
        g_pBazaarSearchWnd->Activate();   // 0x00405686 (was g_0x00405686(), ECX already the window)
    }
}
