#include "EQ_CharCreateS.h"
#include "EQ_Character.h"   // the constants this file now names
#include "CFacePick.h"
// 0x004abc6d CDisplay_DoClassRandomAnimation -- natural nested-if source, no gotos
#include "CDisplay.h"
extern "C" unsigned char g_0x008092d8;    // is_new_ui
#include "EQMisc.h"
int number_from_set(int valueArray, ...);   // definer's C++ declaration; 0x004f36b7

#include "EQPlayer.h"
#include "EQPMInfo.h"




// 0x004abc6d
void CDisplay::DoClassRandomAnimation(EQPlayer* entity)
{
    int animationId_00 = 0x20;
    int isRandomAnimation = 0;
    if (GameTimeMs >= entity->ActorInfo->Unknown064) {
        entity->ActorInfo->Unknown064 = (RandNbr() % 0xb + 5) * 1000 + GameTimeMs;
        if ((g_pCharCreateS != 0 && g_pCharCreateS->FeatureType != 0) ||
            (g_bNewUI != 0 && g_pFacePick->Mode != 0)) {
            animationId_00 = 0x20;
        } else {
            isRandomAnimation = 1;
            switch (entity->Class) {
            case CLASS_WARRIOR:
                animationId_00 = number_from_set(0x1a, 1, 2, 3, 4, 5, 6, 7, 8, 0x1b, -1);   // 0x004f36b7
                break;
            case CLASS_MONK:
                animationId_00 = number_from_set(0x1a, 1, 0xb, 0x2e, 5, 6, 0x2d, 8, 0x2f, -1);   // 0x004f36b7
                break;
            case CLASS_ROGUE:
                animationId_00 = number_from_set(0x1a, 2, 5, 6, 8, 4, -1);   // 0x004f36b7
                break;
            case CLASS_RANGER:
                animationId_00 = number_from_set(0x1a, 1, 2, 3, 5, 6, 8, 9, 0x2a, 0x2b, 0x2c, -1);   // 0x004f36b7
                break;
            case CLASS_BARD:
                animationId_00 = number_from_set(0x1a, 0x29, 2, 3, 5, 6, 0x27, 0x28, -1);   // 0x004f36b7
                break;
            case CLASS_PALADIN:
            case CLASS_SHADOWKNIGHT:
                animationId_00 = number_from_set(0x1a, 2, 3, 5, 6, 7, 8, 0x3c, 0x2a, 0x2b, 0x2c, -1);   // 0x004f36b7
                break;
            case CLASS_BEASTLORD:
                animationId_00 = number_from_set(0x1a, 1, 2, 3, 5, 6, 8, 0x2a, 0x2b, 0x2c, -1);   // 0x004f36b7
                break;
            case CLASS_CLERIC:
            case CLASS_DRUID:
            case CLASS_SHAMAN:
                animationId_00 = number_from_set(0x1a, 0x2a, 2, 3, 5, 0x2b, 0x2c, 8, -1);   // 0x004f36b7
                break;
            case CLASS_NECROMANCER:
            case CLASS_WIZARD:
            case CLASS_MAGICIAN:
            case CLASS_ENCHANTER:
                animationId_00 = number_from_set(0x1a, 0x2a, 2, 0x2b, 5, 0x45, 0x2c, 8, 0x45, -1);   // 0x004f36b7
                break;
            default:
                animationId_00 = number_from_set(0x1a, 1, 2, 3, 5, 6, 7, 8, -1);   // 0x004f36b7
            }
        }
    }
    if (animationId_00 != entity->ActorInfo->Animation)
        (this->*(void (CDisplay::*)(EQPlayer*, int, int, int, float, int))(void (CDisplay::*)(EQPlayer*, int, int, int, float, float))&CDisplay::PlayAnimationTrack)(entity, animationId_00, isRandomAnimation, 0, 1.0f, 1);   // 0x004d933a (definer takes float blendTime; overload selected first)
}
