#include "CTradeWnd.h"
#include "CGiveWnd.h"
// 0x0041ecb1 CGiveWnd_Deactivate
#include "CXWnd.h"
void CGiveWnd::Deactivate()   // 0x0041ecb1
{
    Activated = 0;
    ((CXWnd*)(this))->Show(0, 1); // 0x00572310
    CTradeWnd* tradeWnd = g_pTradeWnd;
    if (tradeWnd->Activated) { tradeWnd->Deactivate(); }
}
