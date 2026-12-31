#include "EqSoundManager.h"
#include "Packets.h"   // sell_msg, message 0x4035
#include "EQPlayer.h"
#include "EQ_PC.h"
#include <time.h>  // time (the real C runtime header)
extern int g_0x00798730; // best guess: g_currentZoneTime_or_globalTimerTick
extern "C" int g_0x007d0254; // best guess: g_actionInProgress; C, decided for this address
// 0x00427ad6 t81 - ASSUMPTION KILLED #2:
// "clean else-if was already tried and normalizes to 85B" (t48).
// FALSE: t48's arm order was BUY / CM1(itemId<0) / ZEROH(else). The ORIGINAL arm order is
// BUY / ZEROH(itemId>=0) / CM1(itemId==-1) -- zeroh SECOND, cm1 LAST. That is what makes the
// top `jl` thread past arm2's known-false `cmp ax,si` straight to cm1 at 0x427c55, and puts
// print's 2nd copy in arm2 (physically before cm1) so machine cross-jump can back-jump to arm1.
// NO goto anywhere -- goto cm1 is what hoisted cm1 into the middle of zeroh.

extern "C" int g_0x00798708[];
extern "C" int g_0x007986e0[];

extern "C" int __cdecl HandleMoney(EQ_PC*, long);   // 0x004f2e27


#include "CEverQuest.h"
#include "EQ_Item.h"
#include "StringTable.h"

#pragma optimize("y", off)
#include "CMerchantWnd.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8
void CMerchantWnd::FinishBuyingItem(sell_msg* msg)   // 0x00427ad6
{
    char buf[512];
    int zero = 0;
    char* result;

    if (g_WaitingForServerAck > zero) {
        g_WaitingForServerAck--;
    } else {
        g_WaitingForServerAck = zero;
    }

    g_0x00798730++;
    if (g_0x00798730 > 9) {
        g_0x00798730 = zero;
    }

    g_0x00798708[g_0x00798730] = 0xd;
    g_0x007986e0[g_0x00798730] = ((int)time((long*)(zero)));  // 0x005c664d

    if (msg->slot >= 0x50) return;

    if (msg->slot >= 0 && Items[msg->slot] != 0) {
        if (HandleMoney(g_pCharInfo, msg->value) == 0) {   // 0x004f2e27
            g_pCharInfo->Copper = zero;
            g_pCharInfo->Silver = zero;
            g_pCharInfo->Gold = zero;
            g_pCharInfo->Platinum = zero;
        } else {
            g_pEqSoundManager->WavePlay(0x8a, (void*)(zero)); // 0x004d518b
        }
        if (g_pMerchant == 0) {
            build_token_string_PARAM((char*)(buf), (int)(STR_YOU_GIVE_TO), (char*)((int)((EQ_Item*)Items[msg->slot])->ValueSBuy(MerchantGreed, msg->quantity)), (char*)("the merchant"), 0, 0, 0, 0, 0, 0, 0) /* ValueSBuy 0x004cdcaa */;   // 0x005fd570
        } else {
            build_token_string_PARAM((char*)(buf), (int)(STR_YOU_GIVE_TO), (char*)((int)((EQ_Item*)Items[msg->slot])->ValueSBuy(MerchantGreed, msg->quantity)), (char*)(g_pEverQuest->trimName(g_pMerchant->Name)), 0, 0, 0, 0, 0, 0, 0) /* ValueSBuy 0x004cdcaa */; // 0x00537d39
        }
        result = buf;
        g_pEverQuest->dsp_chat((char*)((int)result)); // 0x005380fd
    } else if (msg->slot >= 0) {
        if (Items[msg->slot] != 0) {
            ::operator delete((void *)(Items[msg->slot]));  // 0x005c63b3
            Items[msg->slot] = (EQ_Item*)zero;
        }
        result = g_pStringTable->getString(STR_ALREADY_SOLD, (bool*)(zero));   // 0x007f9490; 0x00550efe
        g_pEverQuest->dsp_chat((char*)((int)result)); // 0x005380fd
    } else if (msg->slot == -1) {
        g_pEverQuest->dsp_chat( (char*)(// 0x00537f99
            (int)g_pStringTable->getString(STR_COULD_NOT_PURCHASE_YOU_MAY_ONLY, (bool*)((char*)((char*)((char*)((char*)((char*)((char*)((char*)((char*)((char*)((char*)((char*)((char*)(zero))))))))))))))), 0xd, 1);   // 0x007f9490; 0x00550efe
    }
}
#pragma optimize("", on)
