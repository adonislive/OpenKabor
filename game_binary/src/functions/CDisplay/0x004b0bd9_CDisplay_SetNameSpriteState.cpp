#include "CCharacterSelect.h"
#include "EQ_PC.h"
#include <stdio.h>  // sprintf (the real C runtime header)
#include <string.h>  // strcpy, strcat (the real C runtime header)

#include "CDisplay.h"
char* __cdecl GetPlayerGuildName(short guildId);                            // 0x0054c7e1


extern "C" unsigned char g_0x008092d8;   // is_new_ui


#include "StringTable.h"

#include "CEverQuest.h"

#include "EQPlayer.h"



#include "EQWorldData.h"
#include "EQPMInfo.h"
#include "EQMisc.h"   // g_ShowNames
// 0x004b0bd9
int CDisplay::SetNameSpriteState(EQPlayer* entity, int showNameSprite)
{
    int zero = 0;
    char fmtBuf[0x400];
    char nameBuf[0x200];
    char flag_b;
    char* sep;
    char* textPtr;
    char* strcpyArg;
    EQPMInfo* Actor;
    int dag;
    int r184;
    unsigned short race;
    EQ_PC* ci;
    int cs;
    int m124;

    if (entity != 0) {
    if (WorldDisplayStarted == zero) {
        Actor = entity->ActorInfo;
        if (Actor != (EQPMInfo*)zero) {
            dag = (int)(Actor)->DagHeadPoint;
            if (dag != zero) {
                ChangeDagStringSprite(dag, NameFont, 0);
            }
        }
    } else {

    flag_b = entity->Type;
    if (flag_b != 0) {
    race = entity->Race;
    if (race == RACE_SKELETON) {
        if ((short)entity->PetOwnerSpawnId == 0)
            goto L_c66;
    }
    if (race == RACE_GARGOYLE) goto L_c66;
    if (race == RACE_MIMIC) goto L_c66;
    if (race == 0x118) goto L_c66;   // a race id without a client text (GetRaceDesc names none): stays a number
    if (race == RACE_ENT) goto L_c66;
    goto L_cb9;

L_c66:
    if (entity->Race == RACE_SKELETON) {
        Actor = entity->ActorInfo;
        if (Actor->Animation == 0x10)
            goto L_c98;
    }
    Actor = entity->ActorInfo;
    r184 = Actor->Animation;
    if (r184 == 0x21) goto L_c98;
    if (r184 == 0x26) goto L_c98;
    if (race != RACE_ENT) goto L_cb9;
L_c98:
    dag = (int)(Actor)->DagHeadPoint;
    if (dag != zero) {
        ChangeDagStringSprite(dag, NameFont, 0);
    }
    } else {

L_cb9:
    Actor = entity->ActorInfo;
    if (Actor == (EQPMInfo*)zero)
        return 0;
    dag = (int)(Actor)->DagHeadPoint;
    if (dag == zero)
        return 0;
    if (g_bNewUI != 0) {
        cs = (int)g_pCharacterSelect;
        if (cs != zero) {
            if (((CCharacterSelect*)cs)->Activated != 0) {
                g_pEQWorldData->GetFullZoneName((int)entity->ZoneId, nameBuf); // 0x00523e49
                sprintf(fmtBuf, "%s [%d %s]\n%s", entity->Name,  // 0x005c5f6c; 0x00605248
                             entity->Level,
                             g_pEverQuest->GetClassDesc(entity->Class), // 0x0052d5f1
                             nameBuf);
                textPtr = fmtBuf;
                goto L_fd8;
            }
        }
    }
    // L_d4b -- backward feeders of L_ca2/ret1: inline own copies (cross-jump backward)
    if (showNameSprite == zero) {
        ChangeDagStringSprite(dag, NameFont, 0);
        return 1;
    }
    if (g_ShowNames <= zero) {
        if (flag_b != 1) {
            ChangeDagStringSprite(dag, NameFont, 0);
            return 1;
        }
    }
    race = entity->Race;
    nameBuf[0] = 0;
    if (race >= 0x8cd) {
        strcpyArg = entity->Name;
        goto L_1139;
    }
    if (flag_b == 0) {
    flag_b = 1;
    if (entity->AnonymousState != zero) {
        if (entity->IsRoleplaying() == 0)
            flag_b = 0;
    }
    // L_da2
    Actor = entity->ActorInfo;
    sep = " ";   // 0x005fbefc
    if (Actor->IsTrader == 1) {
        ci = g_pCharInfo;
        if (ci != (EQ_PC*)zero) {
            if (ci->ZoneId == 0x97) {
                strcat(nameBuf, g_pStringTable->getString(STR_TRADER, 0));  // 0x007f9490; 0x005c63d0; 0x00550efe
            }
        }
        goto L_e3d;
    }
    // L_ded
    m124 = (int)entity->AlternateAdvancementRank;
    if (m124 <= zero) goto L_e3d;
    if (entity->Gender == GENDER_NEUTER) goto L_e3d;
    if (g_ShowNames <= 3) goto L_e3d;
    strcat(nameBuf, g_pEverQuest->GetTitleDesc(  // 0x005c63d0; 0x0052eb69
                     entity->Class, m124,
                     entity->Gender));
    strcat(nameBuf, sep);  // 0x005c63d0

L_e3d:
    if (entity->VisibilityState == 1) {
        strcat(nameBuf, "(");  // 0x005c63d0; 0x00605244
        strcat(nameBuf, g_pEverQuest->trimName(entity->Name));  // 0x005c63d0; 0x00537d39
        strcat(nameBuf, ")");  // 0x005c63d0; 0x00605240
    } else {
        strcat(nameBuf, g_pEverQuest->trimName(entity->Name));  // 0x005c63d0; 0x00537d39
    }
    // L_ea9
    if (g_bNewUI != 0) {
    // new UI
    if (g_ShowNames > 1) {
        strcat(nameBuf, sep);  // 0x005c63d0
        strcat(nameBuf, g_pEverQuest->trimName(entity->LastName));  // 0x005c63d0; 0x00537d39
    }
    Actor = entity->ActorInfo;
    if (Actor->IsLookingForGroup == 1) {
        strcat(nameBuf, g_pStringTable->getString(STR_WHOALL_LFG, 0));  // 0x007f9490; 0x005c63d0; 0x00550efe
    }
    if (entity->IsPlayerKill == 0) {
        if (entity->IsAwayFromKeyboard != zero) {
            strcat(nameBuf, g_pStringTable->getString(STR_WHOALL_AFK, 0));  // 0x007f9490; 0x005c63d0; 0x00550efe
        }
        if (entity->IsLinkDead != 0) {
            strcat(nameBuf, g_pStringTable->getString(STR_LD, 0));  // 0x007f9490; 0x005c63d0; 0x00550efe
        }
    }
    // L_f75
    if (g_ShowNames > 2) {
        if (flag_b == 1) {
            if (entity->GuildId != -1) {
                strcat(nameBuf, "\n<");  // 0x005c63d0; 0x0060523c
                strcat(nameBuf, GetPlayerGuildName(entity->GuildId));  // 0x0054c7e1; 0x005c63d0
                strcat(nameBuf, ">");  // 0x005c63d0; 0x005fbb8c
            }
        }
    }
    } else {
    // old UI
    if (g_ShowNames > 1) {
        strcat(nameBuf, sep);  // 0x005c63d0
        strcat(nameBuf, g_pEverQuest->trimName(entity->LastName));  // 0x005c63d0; 0x00537d39
        if (g_ShowNames > 2) {
            if (flag_b == 1) {
                if (entity->GuildId != -1) {
                    strcat(nameBuf, " <");  // 0x005c63d0; 0x00605238
                    strcat(nameBuf, GetPlayerGuildName(entity->GuildId));  // 0x0054c7e1; 0x005c63d0
                    strcat(nameBuf, ">");  // 0x005c63d0; 0x005fbb8c
                }
            }
        }
    }
    Actor = entity->ActorInfo;
    if (Actor->IsLookingForGroup == 1) {
        strcat(nameBuf, g_pStringTable->getString(STR_WHOALL_LFG, 0));  // 0x007f9490; 0x005c63d0; 0x00550efe
    }
    if (entity->IsPlayerKill != 0)
        goto L_fcf;
    if (entity->IsAwayFromKeyboard != zero) {
        strcat(nameBuf, g_pStringTable->getString(STR_WHOALL_AFK, 0));  // 0x007f9490; 0x005c63d0; 0x00550efe
    }
    if (entity->IsLinkDead == 0)
        goto L_fcf;
    strcat(nameBuf, g_pStringTable->getString(STR_LD, 0));  // 0x007f9490; 0x005c63d0; 0x00550efe
    goto L_fcf;
    }

    } else {
L_112a:
    strcpyArg = g_pEverQuest->trimName(entity->Name); // 0x00537d39
L_1139:
    strcpy(nameBuf, strcpyArg);  // 0x005c63c0
    }

L_fcf:
    textPtr = nameBuf;
L_fd8:
    Actor = entity->ActorInfo;
    ChangeDagStringSprite((int)(Actor)->DagHeadPoint, NameFont, textPtr);
    SetNameSpriteTint(entity);
    return 1;

    }
    return 1;
    }
    }
    return 0;
}
