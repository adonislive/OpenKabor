#include "CEverQuest.h"
#include "EQ_Character.h"   // the constants this file now names
// 0x004a02e8 CDisplay_SetDefaultITAttachments

#include <stdio.h>  // sprintf (the real C runtime header)
#include <string.h>  // strcpy (the real C runtime header)
#include "CDisplay.h"
extern "C" int g_0x005fba28;   // empty string


#include "EQPlayer.h"
#include "EQPMInfo.h"




#pragma optimize("y", off)

// 0x004a02e8
// Mac and PPC take EQPlayer* first (__ZN8CDisplay23SetDefaultITAttachmentsEP8EQPlayerii). int is kept on purpose: the body
// reuses that slot for ints, and with EQPlayer* (copied into an int local, or aliased as an int&) this function's own code
// changes (0 of 4 both ways).
void CDisplay::SetDefaultITAttachments(int self, int startSlot, int arg3)   // self: the spawn on entry (copied to entity, read through casts); the body reuses the slot for ints below
{
    char attachmentPath[128];
    int endSlot;
    int isSpecialArmor;
    int primaryDagPtr;
    char tint[4];
    int secondaryDagPtr;
    int entity;
    int armorType;
    int primaryId;
    int slot;
    int cap;
    int c;
    short raceId;
    int animId;

    entity = self;
    isSpecialArmor = 0;
    if (((EQPlayer*)entity)->LegalPlayerRace(-1) != 1) return; // 0x0050bd9d

    endSlot = startSlot;
    if (startSlot == -1) endSlot = 6;

    if (((EQPlayer*)entity)->GetArmorType(1) >= 10 && // 0x00520020
        ((EQPlayer*)entity)->GetArmorType(1) <= 0x10) { // 0x00520020
        isSpecialArmor = 1;
    }
    if (startSlot < 0) slot = 0;
    else slot = startSlot;

    while (1) {
        cap = endSlot;
        if (endSlot >= 6) cap = 6;
        if (slot > cap) break;

        c = ((EQPlayer*)entity)->EquipmentMaterialColor[slot];
        tint[2] = (char)((unsigned int)c >> 16);
        tint[1] = (char)((unsigned int)c >> 8);
        tint[0] = *(char*)&((EQPlayer*)entity)->EquipmentMaterialColor[slot];   // its low byte, read as a byte (as the bytes do)
        tint[3] = 0;
        primaryId = 0;
        secondaryDagPtr = 0;
        self = 0;
        armorType = ((EQPlayer*)entity)->GetArmorType(slot); // 0x00520020
        primaryDagPtr = GetDagPointerByITS((EQPlayer*)entity, slot, 0); // 0x004a00d9

        if (slot == 0) {
            raceId = (short)((EQPlayer*)entity)->Race;
            if (raceId == RACE_ERUDITE && isSpecialArmor == 1) goto L05de;
            if (raceId != RACE_BARBARIAN) {
                if (armorType == 0xf0) goto L03eb;
                if (armorType != 3) goto L040b;
                if (raceId == RACE_IKSAR || raceId == RACE_VAH_SHIR) goto L0418;
            L03eb:
                if (raceId == RACE_IKSAR || raceId == RACE_VAH_SHIR) primaryId = 0x138b;
                else primaryId = 0x13a4;
                goto L05c7;
            }
        L040b:
            if (armorType == 0xf1) goto L042f;
            if (armorType < 3) goto L041e;
        L0418:
            if (raceId != RACE_BARBARIAN) {
            L041e:
                if (armorType >= 0xf0) {
                    primaryId = armorType + 0x1388;
                    goto L05c7;
                }
                primaryId = armorType + 0x1388;
                goto L05c7;
            }
        L042f:
            primaryId = 0x13a5;
            goto L05c7;
        } else {
            if (slot == 1) {
                secondaryDagPtr = GetDagPointerByITS((EQPlayer*)entity, slot, 1); // 0x004a00d9
                if (armorType >= 0) {
                    if (armorType > 3) {
                        if (armorType > 9 && armorType <= 0x10) {
                            self = armorType + 0xf96;
                            if ((short)((EQPlayer*)entity)->Race == RACE_ERUDITE) {
                                ChangeDag((int)((EQPlayer*)entity)->ActorInfo->DagHead, (char*)((int)&g_0x005fba28)); // 0x004b088f
                            }
                        }
                    } else {
                        if (armorType == 3) primaryId = 6000;
                        else primaryId = 0;
                        self = armorType + 0xfaa;
                        if ((short)((EQPlayer*)entity)->Race == RACE_GNOME &&
                            (char)((EQPlayer*)entity)->Gender == GENDER_FEMALE &&
                            armorType == 1) {
                            self = 0;
                        }
                        primaryDagPtr = GetDagPointerByITS((EQPlayer*)entity, slot, 0); // 0x004a00d9
                    }
                }
                goto L05c7;
            }
            if (slot == 2) {
                secondaryDagPtr = GetDagPointerByITS((EQPlayer*)entity, slot, 1); // 0x004a00d9
                switch (armorType) {
                    case 0: primaryId = 7000; break;
                    case 1: primaryId = 0x1b5a; break;
                    case 2: primaryId = 0x1b5c; break;
                    case 3: primaryId = 0x1b5e; break;
                    default: goto L05c7;
                }
            } else if (slot == 3) {
                secondaryDagPtr = GetDagPointerByITS((EQPlayer*)entity, slot, 1); // 0x004a00d9
                switch (armorType) {
                    case 0: primaryId = 8000; break;
                    case 1: primaryId = 0x1f42; break;
                    case 2: primaryId = 0x1f44; break;
                    case 3: primaryId = 0x1f46; break;
                    default: goto L05c7;
                }
            } else if (slot == 5) {
                primaryId = armorType + 0xfb4;
                goto L05c7;
            } else if (slot == 6) {
                secondaryDagPtr = GetDagPointerByITS((EQPlayer*)entity, slot, 1); // 0x004a00d9
                switch (armorType) {
                    case 0: primaryId = 9000; break;
                    case 1: primaryId = 0x232a; break;
                    case 2: primaryId = 0x232c; break;
                    case 3: primaryId = 0x232e; break;
                    default: goto L05c7;
                }
            } else {
                goto L05c7;
            }
            self = primaryId + 1;
        }
    L05c7:
        if (isSpecialArmor && slot != 0 && slot != 1) {
            primaryId = 0;
            self = 0;
        }
    L05de:
        if (primaryDagPtr != 0) {
            if (primaryId == 0) {
                strcpy(attachmentPath, (char*)&g_0x005fba28);  // 0x005c63c0
            } else {
                primaryId += GetRaceSexITOffset((EQPlayer*)entity); // 0x0049f7c7
                sprintf(attachmentPath, "IT%d", primaryId);  // 0x005c5f6c; 0x00603bd4
            }
            ChangeDag(primaryDagPtr, (char*)((int)attachmentPath)); // 0x004b088f
            SetDagSpriteTint(primaryDagPtr, tint); // 0x0049ff51
        }
        if (secondaryDagPtr != 0) {
            if (self == 0) {
                strcpy(attachmentPath, (char*)&g_0x005fba28);  // 0x005c63c0
            } else {
                self += GetRaceSexITOffset((EQPlayer*)entity); // 0x0049f7c7
                sprintf(attachmentPath, "IT%d", self);  // 0x005c5f6c; 0x00603bd4
            }
            ChangeDag(secondaryDagPtr, (char*)((int)attachmentPath)); // 0x004b088f
            SetDagSpriteTint(secondaryDagPtr, tint); // 0x0049ff51
        }
        if (slot == 0) SetDefaultITAttachments_DagColor((EQPlayer*)entity); // 0x004a0714
        slot++;
    }
    if (g_pEverQuest->GameState == 2 &&
        ((EQPlayer*)entity)->ActorInfo->Animation != 0x47) {
        (this->*(void (CDisplay::*)(EQPlayer*, int, int, int, float, int))(void (CDisplay::*)(EQPlayer*, int, int, int, float, float))&CDisplay::PlayAnimationTrack)((EQPlayer*)entity, 0x47, 1, 0, 1.0f, 2);   // 0x004d933a (overload selected, then re-typed: the caller's int last argument kept)
    } else if ((char)((EQPlayer*)entity)->StandingState == 0x64) {
        (this->*(void (CDisplay::*)(EQPlayer*, int, int, int, float, int))(void (CDisplay::*)(EQPlayer*, int, int, int, float, float))&CDisplay::PlayAnimationTrack)((EQPlayer*)entity, 0x20, 1, 0, 1.0f, 2);   // 0x004d933a (overload selected, then re-typed: the caller's int last argument kept)
    } else {
        (this->*(void (CDisplay::*)(EQPlayer*, int, int, int, float, int))(void (CDisplay::*)(EQPlayer*, int, int, int, float, float))&CDisplay::PlayAnimationTrack)((EQPlayer*)entity, 0x1a, 1, 0, 1.0f, 2);   // 0x004d933a (overload selected, then re-typed: the caller's int last argument kept)
    }
}
