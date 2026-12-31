#include "EQPlayer.h"
#include "EQMisc.h"   // g_CharacterNameSpritesOn
extern int g_0x0063d6c8; // best guess: ShowPlayersNamesBoolean
#include "CDisplay.h"

// 0x004b143b CDisplay_TurnCharacterNameSpritesOn

// 0x004b143b
int CDisplay::TurnCharacterNameSpritesOn() {
    g_CharacterNameSpritesOn = 1;   // 0x0063d6c8
    EQPlayer* e = g_pEntityList;
    while (e) {
        if (e->Type == 0)
            SetNameSpriteState(e, 1);
        e = e->Next;
    }
    return 1;
}
