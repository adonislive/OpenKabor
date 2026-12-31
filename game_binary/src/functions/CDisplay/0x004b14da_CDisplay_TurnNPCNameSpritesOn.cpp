#include "EQMisc.h"   // g_NPCNameSpritesOff
extern int g_0x0063d6cc; // best guess: EQ_IS_SHOW_NPC_NAMES_ENABLED
#include "CDisplay.h"
#include "EQPlayer.h"

// 0x004b14da CDisplay_TurnNPCNameSpritesOn

// 0x004b14da
int CDisplay::TurnNPCNameSpritesOn() {
    g_NPCNameSpritesOff = 0;   // 0x0063d6cc
    EQPlayer* e = g_pEntityList;
    while (e) {
        if (e->Type != 0)
            SetNameSpriteState(e, 0);
        e = e->Next;
    }
    return 1;
}

