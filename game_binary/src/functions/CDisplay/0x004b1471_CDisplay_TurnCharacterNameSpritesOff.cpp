#include "EQMisc.h"   // g_CharacterNameSpritesOn
extern int g_0x0063d6c8; // best guess: ShowPlayersNamesBoolean
#include "CDisplay.h"
#include "EQPlayer.h"

// 0x004b1471 CDisplay_TurnCharacterNameSpritesOff

// 0x004b1471
int CDisplay::TurnCharacterNameSpritesOff() {
    g_CharacterNameSpritesOn = 0;   // 0x0063d6c8
    EQPlayer* e = g_pEntityList;
    while (e) {
        if (e->Type == 0)
            SetNameSpriteState(e, 0);
        e = e->Next;
    }
    return 1;
}

