#include "EQ_PC.h"
#include <stdio.h>  // sprintf (the real C runtime header)
#include <string.h>  // strcpy, strncpy, strcat (the real C runtime header)
#include "EQMisc.h"   // gVeliousEnabled
extern int g_0x007cf1ec; // spellsNeedRefresh
extern int g_0x007cf210; // best guess: null_00000000h_007cf210
extern int g_0x007cf214; // best guess: null_00000000h_007cf214
extern int g_0x007cf218; // best guess: null_00000000h_007cf218
extern int g_0x007cf21c; // best guess: null_00000000h_007cf21c
extern int g_0x007cf220; // best guess: null_00000000h_007cf220
extern int g_0x007cf224; // best guess: null_00000000h_007cf224
extern int g_0x007cf228; // best guess: null_00000000h_007cf228
// 0x004a1eb7 CDisplay_SwapMaterial

#include "CDisplay.h"



#include "EQPlayer.h"
#include "EQPMInfo.h"
#include "EQGfx_Dx8.h"   // s3dGetNumSkinsAttachedToHierarchicalSprite



// 0x004a1eb7
int CDisplay::SwapMaterial(EQPlayer* self, int equipSlot, int primaryTextureId, int secondaryTextureId, int materialId, unsigned char textureFlag)
{
    char alt1[64];
    char alt2[64];
    char actorTag[16];
    char slotPrefix[16];
    char materialPath2[64];
    char materialPath1[64];
    int dag;
    int replacementSuccess;
    int maxTextureId;
    int entityClass;
    EQPMInfo* actorInfo;
    int value;
    int i;





    unsigned char color[4];


    maxTextureId = 0x10;
    replacementSuccess = 1;

    if (self->Type == 1) {
        maxTextureId = 0x35;
    } else if (g_pCharInfo != 0 && (g_pCharInfo->Expansions & 2) != 0) {
        maxTextureId = 0x17;
    } else if (gVeliousEnabled == 1) {   // 0x007cf1ec
        maxTextureId = 0x17;
    }

    if (self == 0) return 0;
    actorInfo = self->ActorInfo;
    if (actorInfo == 0) return 0;
    if ((int)(actorInfo)->ActorInstance == 0) return 0;
    if ((int)(actorInfo)->Prototype == 0) return 0;

    entityClass = self->Class;

    if (primaryTextureId == 7) {
        primaryTextureId = 2;
        if ((short)self->Race == RACE_IKSAR) primaryTextureId = 3;
    }
    if (secondaryTextureId == 7) {
        secondaryTextureId = 2;
        if ((short)self->Race == RACE_IKSAR) secondaryTextureId = 3;
    }

    dag = (int)(actorInfo)->ModelInfo;
    if (dag == 0) return 0;
    if (s3dGetNumSkinsAttachedToHierarchicalSprite(dag) < 1) return 0;   // 0x007f9844

    if (self->Texture != 0xff) {
        SwapNPCMaterials(self);
        return 0;
    }

    color[2] = (unsigned char)(materialId >> 16);
    color[1] = (unsigned char)(materialId >> 8);
    color[0] = (unsigned char)materialId;
    self->GetActorTag(actorTag); // 0x0050845d

    switch (equipSlot) {
    case 0: return 0;
    case 1: strcpy(slotPrefix, "CH"); break;  // 0x005c63c0; 0x00603ca0
    case 2: strcpy(slotPrefix, "UA"); break;  // 0x005c63c0; 0x00603ca4
    case 3: strcpy(slotPrefix, "FA"); break;  // 0x005c63c0; 0x00603ca8
    case 4: strcpy(slotPrefix, "HN"); break;  // 0x005c63c0; 0x00603cac
    case 5: strcpy(slotPrefix, "LG"); break;  // 0x005c63c0; 0x00603cb0
    case 6: strcpy(slotPrefix, "FT"); break;  // 0x005c63c0; 0x00603cb4
    default: return 0;
    }




    switch (primaryTextureId) {
    case 4:    if (self->Class != CLASS_MONK) primaryTextureId = 1; break;
    case 0x11: if (g_0x007cf210 == 0) primaryTextureId = 1; break;
    case 0x12: if (g_0x007cf214 == 0) primaryTextureId = 2; break;
    case 0x13: if (g_0x007cf218 == 0) primaryTextureId = 3; break;
    case 0x16: if (g_0x007cf224 == 0) primaryTextureId = 3; break;
    case 0x15: if (g_0x007cf220 == 0) primaryTextureId = 2; break;
    case 0x14: if (g_0x007cf21c == 0) primaryTextureId = 1; break;
    case 0x17: if (g_0x007cf228 == 0) primaryTextureId = ((entityClass != CLASS_MONK) - 1 & 3) + 1; break;
    }

    switch (secondaryTextureId) {
    case 4:    if (self->Class != CLASS_MONK) secondaryTextureId = 1; break;
    case 0x11: if (g_0x007cf210 == 0) secondaryTextureId = 1; break;
    case 0x12: if (g_0x007cf214 == 0) secondaryTextureId = 2; break;
    case 0x13: if (g_0x007cf218 == 0) secondaryTextureId = 3; break;
    case 0x14: if (g_0x007cf21c == 0) secondaryTextureId = 1; break;
    case 0x15: if (g_0x007cf220 == 0) secondaryTextureId = 2; break;
    case 0x16: if (g_0x007cf224 == 0) secondaryTextureId = 3; break;
    case 0x17: if (g_0x007cf228 == 0) secondaryTextureId = ((entityClass != CLASS_MONK) - 1 & 3) + 1; break;
    }

    if (primaryTextureId > maxTextureId) {
        switch (primaryTextureId) {
        case 0x11: primaryTextureId = 1; break;
        case 0x12: primaryTextureId = 2; break;
        case 0x13: primaryTextureId = 3; break;
        case 0x14: primaryTextureId = 1; break;
        case 0x15: primaryTextureId = 2; break;
        case 0x16: primaryTextureId = 3; break;
        case 0x17: primaryTextureId = ((entityClass != CLASS_MONK) - 1 & 3) + 1; break;
        default:   primaryTextureId = 0; break;
        }
    } else if (primaryTextureId == 0x17 && entityClass != CLASS_MONK) {
        primaryTextureId = 1;
    }
    if (secondaryTextureId > maxTextureId) {
        switch (secondaryTextureId) {
        case 0x11: secondaryTextureId = 1; break;
        case 0x12: secondaryTextureId = 2; break;
        case 0x13: secondaryTextureId = 3; break;
        case 0x14: secondaryTextureId = 1; break;
        case 0x15: secondaryTextureId = 2; break;
        case 0x16: secondaryTextureId = 3; break;
        default:   secondaryTextureId = 0; break;
        }
    }
    strcpy(materialPath1, actorTag);  // 0x005c63c0
    strcat(materialPath1, slotPrefix);  // 0x005c63d0
    strcpy(materialPath2, materialPath1);  // 0x005c63c0

    if ((short)self->Race == RACE_VAH_SHIR) {
        sprintf(&materialPath1[5], "%02d%01d1_MDF", secondaryTextureId, (unsigned char)self->Face);  // 0x005c5f6c; 0x00603c90
        sprintf(&materialPath2[5], "%02d%01d1_MDF", primaryTextureId, textureFlag);  // 0x005c5f6c; 0x00603c90
    } else {
        sprintf(&materialPath1[5], "%02d01_MDF", secondaryTextureId);  // 0x005c5f6c; 0x00603c84
        sprintf(&materialPath2[5], "%02d01_MDF", primaryTextureId);  // 0x005c5f6c; 0x00603c84
    }

    switch (equipSlot) {
    case 1:
        if (*(char*)((int)self->ActorInfo->Prototype + 0x3b0) == 0 && (short)self->Race != RACE_VAH_SHIR) {
            if (primaryTextureId < 10 || primaryTextureId > 0x10) {
                if (secondaryTextureId >= 10 && secondaryTextureId <= 0x10) {
                    materialPath1[5] = '0';
                    materialPath1[6] = '0';
                    ReplaceSpecialCloakMaterials(self);
                    SwapBody(self, 1, 0);
                }
                ReplaceMaterial(materialPath1, (int)(materialPath2), dag, (char*)color, 0);
                materialPath1[8]++;
                materialPath2[8]++;
                ReplaceMaterial(materialPath1, (int)(materialPath2), dag, (char*)color, 0);
                if (*(char*)((int)self->ActorInfo->Prototype + 0x3b0) != 0) {
                    materialPath1[8]++;
                    materialPath2[8]++;
                    ReplaceMaterial(materialPath1, (int)(materialPath2), dag, (char*)color, 0);
                }
            } else {
                if (secondaryTextureId < 10 || secondaryTextureId > 0x10) {
                    materialPath2[5] = '0';
                    materialPath2[6] = '0';
                    ReplaceMaterial(materialPath1, (int)(materialPath2), dag, (char*)color, 0);
                    materialPath1[8]++;
                    materialPath2[8]++;
                    ReplaceMaterial(materialPath1, (int)(materialPath2), dag, (char*)color, 0);
                    if (*(char*)((int)self->ActorInfo->Prototype + 0x3b0) != 0) {
                        materialPath1[8]++;
                        materialPath2[8]++;
                        ReplaceMaterial(materialPath1, (int)(materialPath2), dag, (char*)color, 0);
                    } else {
                        SwapBody(self, 0, 1);
                    }
                }
                if (*(char*)((int)self->ActorInfo->Prototype + 0x3b0) == 0) {
                    ReplaceCloakMaterials(primaryTextureId - 6, dag, (int)((char*)color));
                }
            }
            goto done;
        }
        replacementSuccess = ReplaceMaterial(materialPath1, (int)(materialPath2), dag, (char*)color, 0);
        {
            value = 2;
            do {
                materialPath1[8]++;
                materialPath2[8]++;
                ReplaceMaterial(materialPath1, (int)(materialPath2), dag, (char*)color, 0);
                value--;
            } while (value != 0);
        }
        break;
    case 2:
    case 3:
        {
            replacementSuccess = ReplaceMaterial(materialPath1, (int)(materialPath2), dag, (char*)color, 0);
            if (*(char*)((int)self->ActorInfo->Prototype + 0x3b0) == 0 && (short)self->Race != RACE_VAH_SHIR) value = 0;
            else value = 1;
            for (i = 0; i < value; i++) {
                materialPath1[8]++;
                materialPath2[8]++;
                ReplaceMaterial(materialPath1, (int)(materialPath2), dag, (char*)color, 0);
            }
        }
        break;
    case 4:
    case 6:
        {
            replacementSuccess = ReplaceMaterial(materialPath1, (int)(materialPath2), dag, (char*)color, 0);
            if (*(char*)((int)self->ActorInfo->Prototype + 0x3b0) == 0 && (short)self->Race != RACE_VAH_SHIR) value = 1;
            else value = 4;
            for (i = 0; i < value; i++) {
                materialPath1[8]++;
                materialPath2[8]++;
                ReplaceMaterial(materialPath1, (int)(materialPath2), dag, (char*)color, 0);
            }
        }
        break;
    case 5:
        {
            replacementSuccess = ReplaceMaterial(materialPath1, (int)(materialPath2), dag, (char*)color, 0);
            if ((short)self->Race == RACE_VAH_SHIR) {
                strcpy(alt1, materialPath1);  // 0x005c63c0
                strncpy(&alt1[3], "TA", 2);  // 0x005c6f90; 0x00603c80
                strcpy(alt2, materialPath2);  // 0x005c63c0
                strncpy(&alt2[3], "TA", 2);  // 0x005c6f90; 0x00603c80
                if (ReplaceMaterial(alt1, (int)(alt2), dag, (char*)color, 0) == 0) {
                    strncpy(&alt1[3], "TA00", 4);  // 0x005c6f90; 0x00603c78
                    strncpy(&alt2[3], "TA00", 4);  // 0x005c6f90; 0x00603c78
                    ReplaceMaterial(alt1, (int)(alt2), dag, (char*)color, 0);
                }
            }
            if (*(char*)((int)self->ActorInfo->Prototype + 0x3b0) == 0 && (short)self->Race != RACE_VAH_SHIR) value = 2;
            else value = 4;
            for (i = 0; i < value; i++) {
                materialPath1[8]++;
                materialPath2[8]++;
                ReplaceMaterial(materialPath1, (int)(materialPath2), dag, (char*)color, 0);
            }
        }
        break;
    default:
        goto done;
    }
    if (replacementSuccess != 1) return replacementSuccess;
done:
    self->SetArmorType(equipSlot, (unsigned char)primaryTextureId); // 0x0052003c
    value = equipSlot;
    self->EquipmentMaterialColor[value] = materialId;
    return replacementSuccess;
}
