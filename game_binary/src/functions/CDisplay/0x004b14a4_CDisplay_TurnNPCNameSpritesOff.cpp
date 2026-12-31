#include "EQMisc.h"   // g_NPCNameSpritesOff
extern int g_0x0063d6cc; // best guess: EQ_IS_SHOW_NPC_NAMES_ENABLED
#include "CDisplay.h"
#include "EQPlayer.h"

// 0x004b14a4 CDisplay_TurnNPCNameSpritesOff

// 0x004b14a4
int CDisplay::TurnNPCNameSpritesOff() {
    g_NPCNameSpritesOff = 1;   // 0x0063d6cc
    EQPlayer* e = g_pEntityList;
    while (e) {
        if (e->Type != 0)
            SetNameSpriteState(e, 1);
        e = e->Next;
    }
    return 1;
}

