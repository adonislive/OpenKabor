#include "CBazaarWnd.h"
#include "EQMisc.h"   // g_bNewUI

// 0x004ff4d4 /trader

extern "C" unsigned char g_0x008092d8;

class EQPlayer;   // Mac / PPC parameter type of do_trader
// 0x004ff4d4
void do_trader(EQPlayer* arg1, char*)
{
    if (arg1 && g_bNewUI && !g_pBazaarWnd->Activated) {
        g_pBazaarWnd->Activate();   // 0x00407550 (was g_0x00407550(), ECX already the window)
    }
}
