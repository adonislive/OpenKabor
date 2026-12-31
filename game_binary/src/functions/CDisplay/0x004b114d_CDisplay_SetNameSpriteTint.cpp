#include "CCharacterSelect.h"
#include "EQ_Character.h"   // the constants this file now names
extern int g_0x0063d6f4; // counter
extern int g_0x00799758; // g_zoneGravityOverride
// 0x004b114d CDisplay_SetNameSpriteTint

#include "CDisplay.h"
#pragma optimize("y", off)

#include "EQPlayer.h"
#include "EQPMInfo.h"
#include "EQMisc.h"   // g_bNewUI

extern "C" unsigned char g_0x008092d8;   // is_new_ui

#include "EQGfx_Dx8.h"   // s3dSetStringSpriteTint

// 0x004b114d
int CDisplay::SetNameSpriteTint(EQPlayer* entity)
{
    int* spritePtr;
    unsigned char color[4];
    EQPMInfo* ai;
    int dag;

    if (entity != 0 && (ai = entity->ActorInfo) != 0 && (dag = (int)ai->DagHeadPoint) != 0
        && (spritePtr = (int*)_imp__t3dGetDagSprite(dag)) != 0 && *spritePtr == 0x51) {   // 0x007f99fc

    if (g_bNewUI != 0 && g_pCharacterSelect != 0 && g_pCharacterSelect->Activated != 0) {
        color[2] = 0xff;
        color[1] = 0xff;
        color[0] = 0;
        s3dSetStringSpriteTint((int)spritePtr, (char*)color);   // 0x007f9880
        return 1;
    } else {
        if (entity->Race >= 0x8cd) {
            if (entity->HpMax == 0x7d0) {
                color[2] = 0xff;
                color[1] = 0xff;
                color[0] = 0x33;
            } else {
                color[1] = 0xff;
                color[2] = 0x66;
                color[0] = 0;
            }
        } else {
            if ((entity->IsGameMaster & 1) != 0 && entity->Type != 1 && entity->AnonymousState == 0) {
                color[2] = 0x1d;
                color[1] = 0xa6;
                color[0] = 0x4b;
            } else if (entity->Type != 0) {
                color[2] = 0x17;
                color[1] = 0xb8;
                color[0] = 0xad;
            } else if (entity->IsPlayerKill != 0) {
                if (entity->IsRoleplaying()) {
                    color[2] = 0xef;
                    color[1] = 0x5d;
                    color[0] = 0x5d;
                } else {
                    color[2] = 0xa6;
                    color[1] = 0x14;
                    color[0] = 0x14;
                }
            } else if ((ai = entity->ActorInfo) != 0 && ai->IsTrader != 0) {
                color[1] = 0xff;
                color[0] = 0xff;
                color[2] = 0x40;
            } else {
                char rp = entity->IsRoleplaying();
                if (rp && g_0x00799758 == 0) {
                    color[2] = 0x85;
                    color[1] = 0x48;
                    color[0] = 0x9c;
                } else if (entity->IsRoleplaying() && g_0x00799758 == 4) {
                    color[2] = 0x85;
                    color[1] = 0x48;
                    color[0] = 0x9c;
                } else {
                    color[2] = 0x3d;
                    color[1] = 0x6b;
                    color[0] = 0xdc;
                    if (g_0x00799758 == 2) {
                        short race = (short)entity->Race;
                        if (race == RACE_HIGH_ELF || race == RACE_WOOD_ELF || race == RACE_HALF_ELF) {
                            color[2] = 0xff;
                            color[1] = 0xff;
                            color[0] = 0;
                        } else if (race == RACE_DWARF || race == RACE_GNOME || race == RACE_HALFLING) {
                            color[2] = 0x85;
                            color[1] = 0x48;
                            color[0] = 0x9c;
                        }
                        if (race == RACE_HUMAN || race == RACE_BARBARIAN || race == RACE_ERUDITE || race == RACE_VAH_SHIR || race == 0x14a) {   // a race id without a client text (GetRaceDesc names none): stays a number
                            color[2] = 0x3d;
                            color[1] = 0x6b;
                            color[0] = 0xdc;
                        }
                        if (race == RACE_OGRE || race == RACE_TROLL || race == RACE_DARK_ELF || race == RACE_IKSAR) {
                            color[2] = 0xff;
                            color[1] = 0x80;
                            color[0] = 0;
                        }
                    }
                }
            }
        }
        if (entity == g_pTarget) {
            int redComponent = 0xff - (0xff - color[2]) / 10 * g_0x0063d6f4;
            int greenComponent = 0xff - (0xff - color[1]) / 10 * g_0x0063d6f4;
            int blueComponent = 0xff - (0xff - color[0]) / 10 * g_0x0063d6f4;
            if (redComponent < 0) redComponent = 0;
            if (greenComponent < 0) greenComponent = 0;
            if (blueComponent < 0) blueComponent = 0;
            color[2] = (unsigned char)redComponent;
            color[1] = (unsigned char)greenComponent;
            color[0] = (unsigned char)blueComponent;
            if (g_0x0063d6f4 == 10) g_0x0063d6f4 = 0;
            else g_0x0063d6f4 = g_0x0063d6f4 + 1;
        }
        s3dSetStringSpriteTint((int)spritePtr, (char*)color);   // 0x007f9880
        return 1;
    }
    }
    return 0;
}
