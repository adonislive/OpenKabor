#include "CSelectorWnd.h"
#include "CCastSpellWnd.h"
#include "CActionsWnd.h"
#include "CGroupWnd.h"
#include "CDisplay.h"
#include "EQMisc.h"   // g_bNewUI
extern "C" unsigned char g_0x008092d8;
// 0x004a7ca5 CDisplay_KeyMapUpdated
// 0x004a7ca5
void CDisplay::KeyMapUpdated() {
    if (g_bNewUI == 0) return;
    if (g_pSelectorWnd) g_pSelectorWnd->KeyMapUpdated(); // 0x004322a2
    if (g_pCastSpellWnd) g_pCastSpellWnd->KeyMapUpdated();
    if (g_pGroupWnd) g_pGroupWnd->KeyMapUpdated();   /* 0x0041f29c */
    if (g_pActionsWnd) g_pActionsWnd->KeyMapUpdated(); // 0x00402e45
    if (g_pCastSpellWnd) g_pCastSpellWnd->KeyMapUpdated();
    if (g_pGroupWnd) g_pGroupWnd->KeyMapUpdated();   /* 0x0041f29c */
}
