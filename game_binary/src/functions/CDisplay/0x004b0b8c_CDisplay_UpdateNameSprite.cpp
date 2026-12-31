#include "EQPlayer.h"
#include "EQMisc.h"   // g_NPCNameSpritesOff, g_CharacterNameSpritesOn
extern int g_0x0063d6c8; // best guess: ShowPlayersNamesBoolean
extern int g_0x0063d6cc; // best guess: EQ_IS_SHOW_NPC_NAMES_ENABLED

// 0x004b0b8c CDisplay_UpdateNameSprite

#include "CDisplay.h"




// 0x004b0b8c
void CDisplay::UpdateNameSprite(EQPlayer* targetEntity)
{
    EQPlayer* entity = targetEntity;
    if (!targetEntity)
        entity = g_pEntityList;
    while (entity) {
        if (entity->Type != 0) {
            if (g_NPCNameSpritesOff != 0)   // 0x0063d6cc
                SetNameSpriteState(entity, 1);
        } else {
            if (g_CharacterNameSpritesOn != 0)   // 0x0063d6c8
                SetNameSpriteState(entity, 1);
        }
        if (targetEntity)
            break;
        entity = entity->Next;
    }
}
