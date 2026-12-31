#include "CAAWnd.h"
#include "Packets.h"   // ExpUpdate_Struct, message 0x4199
#include "EQ_PC.h"

// 0x004e4458 msg_expup
// PPC names it, msg_expup(const expUpMsg*); ours was msg_exp_update. Message 0x4199 (ExpUpdate): it sets Experience.

extern "C" unsigned char g_0x008092d8;
#include "EQ_Main.h"
#include "EQMisc.h"   // g_bNewUI
extern "C" void __cdecl msg_expup(const ExpUpdate_Struct* msg) {   // 0x004e4458; message 0x4199
    EQ_PC* charInfo = g_pCharInfo;
    if (!charInfo) return;
    charInfo->Experience = msg->exp;
    if (g_bNewUI) {
        if (g_pAAWnd)
            g_pAAWnd->Update();
    } else {
        g_pEQMain->NeedsRedraw = 1;
        g_pEQMain->cacheAltAdvance(); // 0x00453976
    }
}
