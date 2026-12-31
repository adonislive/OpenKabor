#include "EqSoundManager.h"
#include "Packets.h"   // levelUpMsg, message 0x4198
#include "CSkillsSelectWnd.h"
#include "EQPlayer.h"
#include "EQ_PC.h"
// 0x004e06ef msg_levelup
// PPC names it, msg_levelup(connection_t*, ...); ours was msg_level_update (file CEverQuest_HandleWorldMessage_LevelUpdate).
// Message 0x4198 (LevelUpdate), record levelUpMsg.
extern "C" unsigned char g_0x008092d8;
#include "EQ_Main.h"

#include "EQMisc.h"   // g_bNewUI
extern "C" void __cdecl msg_levelup(int unused1, int unused2, levelUpMsg* pkt) {   // 0x004e06ef
    if (!g_pCharInfo) return;
    int oldLevel = (int)g_pCharInfo->Level;
    if (oldLevel >= pkt->level) return;
    if (pkt->level > pkt->highestlevel) {
        g_pCharInfo->PracticePoints += 5;
    }
    g_pCharInfo->Level = (char)pkt->level;
    unsigned char* maxLevel = &g_pCharInfo->HighestLevel;
    if (pkt->level > (int)(unsigned char)*maxLevel) {
        *maxLevel = (char)pkt->level;
    }
    g_pCharInfo->Experience = pkt->experience;
    if (g_bNewUI) {
        if (g_pSkillsSelectWnd)
            g_pSkillsSelectWnd->Refresh(); // 0x00432486
    }
    if (g_pSelf) {
        g_pSelf->Level = (char)g_pCharInfo->Level;
        g_pSelf->InitSneakMod(); // 0x0051f72c
    }
    if (g_pEQMain) {
        g_pEQMain->NeedsRedraw = 1;
    }
    g_pEqSoundManager->WavePlay(0x8b, 0); // 0x004d518b
}
