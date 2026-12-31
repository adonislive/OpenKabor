#include "CTrainWnd.h"
#include "EQ_Character.h"   // the constants this file now names
#include "CSpellBookWnd.h"
#include "CMerchantWnd.h"
#include "CBazaarWnd.h"
#include "CBankWnd.h"
#include "CTradeWnd.h"
#include "CLootWnd.h"
#include "EQPlayer.h"
#include "EQPMInfo.h"
extern "C" int g_0x00798738; // best guess: CampingInProgress (the C name 0x00530829 defines -- SH)

// 0x0054825c CEverQuest_IsOkToTransact
// Mac __ZN10CEverQuest14IsOkToTransactEv, PPC IsOkToTransact__10CEverQuestFv and Zeal (BYTE IsOkToTransact(), game_structures.h:1180) have
// the member with no arguments. It stays a C function on purpose (measured): declared in CEverQuest.h, the
// member renumbers MainThread 0x005589d1's and EventThread 0x00558d39's scope tables ($T5880, $T2670; link_facts/scope_tables.txt pins
// $T5879, $T2669). Since check 1 it takes no arguments, as theirs (the two ints were never read); the callers reach it with the
// CEverQuest pointer in ECX through a reverse union.
extern "C" int g_0x007d0258, g_0x007d0254;
#include "CContainerMgr.h"
#include "EQMisc.h"   // g_WaitingForServerAck
extern "C" CContainerMgr* g_0x0063d6b8;   // the container manager
extern "C" char CEverQuest_IsOkToTransact();   // 0x0054825c
char CEverQuest_IsOkToTransact() {   // 0x0054825c
    int zero = 0;
    EQPlayer* mount = g_pSelf->ActorInfo->AttachedEntity;
    if (mount) {
        char r = (short)(mount)->Race == RACE_BOAT;
        return r;
    }
    if ((int)g_pSelf->ActorInfo->DeathTimer == zero
        && g_CampingInProgress == zero   // 0x00798738
        && g_WaitingForNPC == zero
        && g_WaitingForServerAck == zero
        && (short)g_pSelf->Deity != DEITY_MNPC
        && (int)g_pContainerMgr->WorldContainer == zero   // 0x0063d6b8
        && !(g_pSpellBookWnd && g_pSpellBookWnd->Activated)   // 0x0063d64c
        && !(g_pTrainWnd && g_pTrainWnd->Activated)   // 0x0063d5f4
        && !(g_pBazaarWnd && g_pBazaarWnd->Activated)   // 0x0063d670
        && !(g_pTradeWnd && g_pTradeWnd->Activated)
        && !(g_pBankWnd && g_pBankWnd->Activated)   // 0x0063d654
        && !(g_pMerchantWnd && g_pMerchantWnd->Activated)   // 0x0063d664
        && !(g_pLootWnd && g_pLootWnd->Activated))
        return 1;
    return 0;
}
