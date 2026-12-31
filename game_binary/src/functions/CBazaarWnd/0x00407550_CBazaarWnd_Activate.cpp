#include "CEverQuest.h"
#include "EQMisc.h"   // StartWorldDisplayZoneIndex
extern int g_0x007b9648; // ZoneID
#include "CBazaarWnd.h"
#include "CInvSlotMgr.h"
// 0x00407550 CBazaarWnd_Activate


extern "C" char CEverQuest_IsOkToTransact();   // 0x0054825c

#include "CXStr.h"

#include "CXWnd.h"
#include "CStmlWnd.h"


void CBazaarWnd::Activate()   // 0x00407550
{
    if (StartWorldDisplayZoneIndex != 0x97)   // 0x007b9648
        return;
    union { char (__cdecl* f)(); char (CEverQuest::*m)(); } u;   // 0x0054825c: the definer's C function, called with the CEverQuest pointer in ECX as before (the reverse union)
    u.f = &CEverQuest_IsOkToTransact;   // 0x0054825c
    if (!(g_pEverQuest->*u.m)())
        return;
    ((CXWnd*)(this))->Show(1, 1); // 0x00572310
    Activated = 1;
    ((CStmlWnd*)(((CStmlWnd*)(void*)BazaarText)))->SetSTMLTextWithoutHistory(CXStr(" ")); // 0x00589010; 0x005fbefc
    Init(); // 0x00406aef
    UpdateButtons(); // 0x00407700
    AddBazaarText((char*)((int)"Welcome to your Bazaar Manager Window."), 0xa); // 0x00406cbd; 0x005fbed4
    BuildBazaarItemArray(); // 0x004073a3
    g_pInvSlotMgr->SelectSlot(0); // 0x0063d6b4; 0x00423054
}
