#include "CTradeWnd.h"
#include "CLootWnd.h"
#include "CMerchantWnd.h"
#include "CBankWnd.h"
#include "EQMisc.h"   // g_bNewUI

// 0x00545bbd IsNoSlashWndActive
// cdecl, 0 params

extern "C" unsigned char g_0x008092d8;


extern "C" char __cdecl IsNoSlashWndActive()   // 0x00545bbd
{
    char result = 0;
    if (g_bNewUI) {
        CMerchantWnd* w1 = g_pMerchantWnd;   // 0x0063d664
        if (w1) result = w1->Activated;
        CLootWnd* w2 = g_pLootWnd;
        if (w2) result |= w2->Activated;
        CTradeWnd* w3 = g_pTradeWnd;
        if (w3) result |= w3->Activated;
        CBankWnd* w4 = g_pBankWnd;   // 0x0063d654
        if (w4) result |= w4->Activated;
    }
    return result;
}
