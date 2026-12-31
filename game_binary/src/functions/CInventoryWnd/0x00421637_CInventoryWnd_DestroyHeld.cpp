#include "CDisplay.h"
#include "EQ_Item.h"
#include "EQ_PC.h"   // the real class
#include <string.h>  // strcpy (the real C runtime header)
extern int g_0x00798b1c; // best guess: g_usePixelShaders
// 0x00421637 v57 (session): SEPARATE per-branch buffers b1/b2 (non-overlapping lifetimes ->
//   c2 overlays at same [ebp-0x200] => identical lea bytes but DISTINCT value-numbers => CSE cannot
//   merge the two recompute leas => two arg-first leas => original backward-sink). Duplicated Activate.



#include "StringTable.h"


#pragma optimize("y", off)
#include "CInventoryWnd.h"
#include "CConfirmationDialog.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8
void CInventoryWnd::DestroyHeld()   // 0x00421637
{
    int zero = 0;
    EQ_PC* charInfo = g_pCharInfo;
    if (charInfo != (EQ_PC*)zero) {
        if (g_FastItemDestroy == zero) {   // 0x00798b1c
            if (*(volatile int*)(&charInfo->Inventory[0]) != zero) {   // a qualified read of Inventory[0] on purpose (measured): the plain read changes the code
                char b1[512];
                build_token_string_PARAM((char*)(b1), (int)(STR_ARE_YOU_ABSOLUTELY_SURE_YOU_WANT_TO), charInfo->Inventory[0]->Name, (char*)zero, (char*)zero, (char*)zero, (char*)zero, (char*)zero, (char*)zero, (char*)zero, (char*)zero);
                g_pConfirmationDialog->Activate(5, 0x2710, b1); // 0x0063d5d4; 0x00415a80
            } else if (g_pDisplay->CursorMoneyType != zero) {
                char b2[512];
                char* src = g_pStringTable->getString(STR_ARE_YOU_ABSOLUTELY_SURE_YOU_WANT, (bool*)(zero)); // 0x007f9490; 0x00550efe
                strcpy(b2, src);  // 0x005c63c0
                g_pConfirmationDialog->Activate(5, 0x2710, b2); // 0x0063d5d4; 0x00415a80
            }
        } else {
            charInfo->DestroyHeldItemOrMoney();   // 0x004d0d88 (a member call on the character pointer)
        }
    }
}
#pragma optimize("y", on)
