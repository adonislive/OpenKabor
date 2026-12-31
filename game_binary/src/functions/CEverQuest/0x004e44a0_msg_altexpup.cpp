#include "CAAWnd.h"
#include "EQ_PC.h"
#include "Packets.h"   // AltexpUpMsg, message 0x4223
// 0x004e44a0 msg_altexpup
// PPC names it, msg_altexpup(const AltexpUpMsg*), the same record; ours was msg_aa_exp_update. Message 0x4223 (AAExpUpdate).
extern "C" unsigned char g_0x008092d8;
#include "EQ_Main.h"
#include "EQMisc.h"   // g_bNewUI
extern "C" void __cdecl msg_altexpup(const AltexpUpMsg* msg) {   // 0x004e44a0; message 0x4223
    EQ_PC* charInfo = g_pCharInfo;
    if (!charInfo) return;
    charInfo->AlternateAdvancementExperience = msg->experience;
    g_pCharInfo->AlternateAdvancementUnspent = msg->ability_pts;
    g_pCharInfo->AlternateAdvancementShareOfExpPercent = msg->alt;
    if (g_bNewUI) {
        if (g_pAAWnd)
            g_pAAWnd->Update();
    } else {
        g_pEQMain->NeedsRedraw = 1;
        g_pEQMain->cacheAltAdvance(); // 0x00453976
    }
}
