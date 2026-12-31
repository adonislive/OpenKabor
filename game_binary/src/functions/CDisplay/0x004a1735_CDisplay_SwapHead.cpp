#include <string.h>  // _strnicmp, strcmp, strncmp (the real C runtime header)
#include "EQ_Character.h"   // the constants this file now names
#include <stdio.h>  // sprintf (the real C runtime header)
// 0x004a1735 CDisplay_SwapHead  -- thiscall this=ESI, RET 0x14, EBP frame

#include "CDisplay.h"

extern "C" char g_0x005fba28[];  // ""



#include "EQPlayer.h"
#include "EQPMInfo.h"
#include "EQGfx_Dx8.h"   // s3dGetDMSpriteDefinition, s3dCreateDMSprite, s3dSetDMSpriteMaterialPalette, ...




// 0x004a1735
int CDisplay::SwapHead(EQPlayer* entity, int armorType, int specialHeadType, int materialColor, int updateVisuals)
{
    char targetTagB[64];
    char objTag[64];
    char targetTagA[64];
    char tintTag[64];
    char actorTag[16];
    char itBuf1[12];
    struct { int n; int headFlag; int armorFlag; int savedArmorType; int numSkins; char clr[4]; } fl;
    int k;
    EQPMInfo* actorInfo;
    int skinLink;
    int palette;
    int sprite;
    int j;
    char* fmt;

    fl.armorFlag = 1;
    fl.headFlag = 1;
    fl.savedArmorType = armorType;
    if (entity == 0) return 0;
    actorInfo = (entity)->ActorInfo;
    if (actorInfo == 0) return 0;
    if ((int)(actorInfo)->ActorInstance == 0) return 0;

    if ((int)(actorInfo)->Prototype != 0 && *((char*)(actorInfo->Prototype) + 0x3b0) == 1) {
        if (InfravisionOn != 0) {
            int t = entity->BodyType;
            if (t != 8 && t != BODYTYPE_UNDEAD && t != BODYTYPE_CONSTRUCT && t != BODYTYPE_VAMPYRE)   // a body type without a client text (GetBodyTypeDesc names none): stays a number
                SetPlayerConstantAmbient(entity, (T3D_RGB*)&InfravisionRed);
        }
        entity->SetArmorType(0, (unsigned char)armorType); // 0x0052003c
        entity->EquipmentMaterialColor[0] = materialColor;
        SetDefaultITAttachments((int)(entity), 0, materialColor);
        return 1;
    }

    if ((short)(entity)->Race == RACE_VAH_SHIR) {
        if (InfravisionOn != 0) {
            int t = entity->BodyType;
            if (t != 8 && t != BODYTYPE_UNDEAD && t != BODYTYPE_CONSTRUCT && t != BODYTYPE_VAMPYRE)   // a body type without a client text (GetBodyTypeDesc names none): stays a number
                SetPlayerConstantAmbient(entity, (T3D_RGB*)&InfravisionRed);
        }
        if (armorType > 0 && (armorType <= 3 || armorType == 0xf0)) {
            if (armorType > 3) armorType = 3;
            if ((char)(entity)->Gender == GENDER_FEMALE) armorType += 0x294;
            else armorType += 0x299;
            sprintf(itBuf1, "IT%d", armorType);  // 0x005c5f6c; 0x00603bd4
            g_pDisplay->UpdateItemSlot(entity, 0, itBuf1, updateVisuals);
        } else {
            g_pDisplay->UpdateItemSlot(entity, 0, g_0x005fba28, updateVisuals);
        }
        entity->SetArmorType(0, armorType); // 0x0052003c
        entity->EquipmentMaterialColor[0] = materialColor;
        return 1;
    }

    if (specialHeadType >= 0xf0 && specialHeadType < 0x100)
        specialHeadType = GetAttachedHelmITNum(entity, specialHeadType, &fl.headFlag);   // 0x004a1512
    if (armorType >= 0xf0 && armorType < 0x100)
        armorType = GetAttachedHelmITNum(entity, armorType, &fl.armorFlag);   // 0x004a1512

    if (armorType == 7) {
        armorType = 2;
        if ((short)(entity)->Race == RACE_IKSAR) armorType = 3;
        fl.savedArmorType = armorType;
    }
    if (specialHeadType == 7) {
        specialHeadType = 2;
        if ((short)(entity)->Race == RACE_IKSAR) specialHeadType = 3;
    }

    actorInfo = (entity)->ActorInfo;
    sprite = (int)(actorInfo)->ModelInfo;
    if (sprite == 0) return 0;
    if (_imp__s3dGetNumSkinsAttachedToHierarchicalSprite(sprite) < 1) return 0;   // 0x007f9844
    entity->GetActorTag(actorTag); // 0x0050845d
    fmt = "%sHE%02d_DMSPRITEDEF";   // 0x00603c60
    if (specialHeadType >= 0 && specialHeadType < 0xf0)
        sprintf(targetTagA, fmt, actorTag, specialHeadType);  // 0x005c5f6c
    else
        sprintf(targetTagA, fmt, actorTag, 0);  // 0x005c5f6c

    if (armorType >= 0 && armorType < 0xf0) {
        g_pDisplay->UpdateItemSlot(entity, 0, g_0x005fba28, updateVisuals);
        sprintf(targetTagB, fmt, actorTag, armorType);  // 0x005c5f6c
        fl.numSkins = (int)_imp__s3dGetNumSkinsAttachedToHierarchicalSprite(sprite);   // 0x007f9844
        armorType = 0;
        while (armorType < fl.numSkins) {
            skinLink = _imp__s3dGetSkinAttachedToHierarchicalSprite(armorType, sprite);   // 0x007f9848
            palette = s3dGetDMSpriteDefinition(skinLink);   // 0x007f9830
            if (_imp__t3dGetObjectTag(palette, objTag) != 0) return 0;   // 0x007f9a20
            if (strcmp(objTag, targetTagA) == 0) goto L_paletteSetup1;  // 0x005c6940
            armorType++;
        }
        goto L_post1;
L_paletteSetup1:
    {
        updateVisuals = _imp__s3dGetSkinAttachedToHierarchicalSpriteLinkUpdatesToDAGIndex(armorType, sprite);   // 0x007f984c
        specialHeadType = _imp__s3dGetDMSpriteMaterialPalette(skinLink);   // 0x007f9834
        int ptr = _imp__t3dGetPointerFromDictionary(World, targetTagB);   // 0x007f9a24
        if (ptr == 0) return 0;
        int matPal = s3dCreateDMSprite(World, ptr, 0);   // 0x007f9800
        s3dSetDMSpriteMaterialPalette(matPal, specialHeadType);   // 0x007f9868
        s3dDetachSkinFromHierarchicalSprite(World, armorType, sprite);   // 0x007f9818
        s3dAttachSkinToHierarchicalSprite(sprite, matPal, updateVisuals);   // 0x007f97ec
        fl.clr[0] = (unsigned char)materialColor;
        fl.clr[2] = (unsigned char)(materialColor >> 16);
        fl.clr[1] = (unsigned char)(materialColor >> 8);
        if (materialColor == 0) { fl.clr[2] |= -1; fl.clr[1] |= -1; fl.clr[0] |= -1; }
        int n1 = _imp__s3dGetNumMaterialPaletteEntries(World, specialHeadType);   // 0x007f983c
        fl.n = n1;
        k = 0;
        if (n1 <= 0) goto L_post1;
        do {
            {
                int entry = s3dGetMaterialPaletteEntry(World,   // 0x007f9838
                                         specialHeadType + (int)((char*)&specialHeadType - (char*)&specialHeadType),
                                         k);
                _imp__t3dGetObjectTag(entry, tintTag);   // 0x007f9a20
                if ((_strnicmp(tintTag + 2, "FHE00", 5) == 0 && tintTag[8] == '2')  // 0x005d6660; 0x00603c58
                    || ((short)(entity)->Race == RACE_ERUDITE && strncmp(tintTag, "CLKER", 5) == 0)) {  // 0x005c87b0; 0x00603c50
                    *(int*)(entry + 0x14) = 0x80000002;
                }
                if ((short)(entity)->Race == RACE_BARBARIAN) {
                    if (_strnicmp(tintTag, "BAMHE0003", 9) == 0  // 0x005d6660; 0x00603c44
                        || _strnicmp(tintTag, "BAMHE0004", 9) == 0  // 0x005d6660; 0x00603c38
                        || _strnicmp(tintTag, "CHAIN01", 7) == 0)  // 0x005d6660; 0x00603c30
                        s3dSetMaterialPaletteEntryTint(World, specialHeadType, k, fl.clr);   // 0x007f9874
                } else {
                    if (_strnicmp(tintTag, "HELM", 4) == 0  // 0x005d6660; 0x00603c28
                        || _strnicmp(tintTag, "CHAIN", 5) == 0)  // 0x005d6660; 0x00603c20
                        s3dSetMaterialPaletteEntryTint(World, specialHeadType, k, fl.clr);   // 0x007f9874
                }
                k++;
            }
        } while (k < fl.n);
    }
    goto L_post1;
    }
    else {

    if (armorType >= 0xf0) {
        sprintf(itBuf1 + 8, "IT%d", armorType);  // 0x005c5f6c; 0x00603bd4
        g_pDisplay->UpdateItemSlot(entity, 0, itBuf1 + 8, updateVisuals);
    } else {
        g_pDisplay->UpdateItemSlot(entity, 0, g_0x005fba28, updateVisuals);
    }
    sprintf(targetTagB, fmt, actorTag, 0);  // 0x005c5f6c
    fl.numSkins = (int)_imp__s3dGetNumSkinsAttachedToHierarchicalSprite(sprite);   // 0x007f9844
    armorType = 0;
    while (armorType < fl.numSkins) {
        skinLink = _imp__s3dGetSkinAttachedToHierarchicalSprite(armorType, sprite);   // 0x007f9848
        palette = s3dGetDMSpriteDefinition(skinLink);   // 0x007f9830
        if (_imp__t3dGetObjectTag(palette, objTag) != 0) return 0;   // 0x007f9a20
        if (strcmp(objTag, targetTagA) == 0) goto L_paletteSetup2;  // 0x005c6940
        armorType++;
    }
    goto L_post2;

L_paletteSetup2:
    updateVisuals = _imp__s3dGetSkinAttachedToHierarchicalSpriteLinkUpdatesToDAGIndex(armorType, sprite);   // 0x007f984c
    specialHeadType = _imp__s3dGetDMSpriteMaterialPalette(skinLink);   // 0x007f9834
    {
        int ptr = _imp__t3dGetPointerFromDictionary(World, targetTagB);   // 0x007f9a24
        if (ptr == 0) return 0;
        int matPal = s3dCreateDMSprite(World, ptr, 0);   // 0x007f9800
        s3dSetDMSpriteMaterialPalette(matPal, specialHeadType);   // 0x007f9868
        s3dDetachSkinFromHierarchicalSprite(World, armorType, sprite);   // 0x007f9818
        s3dAttachSkinToHierarchicalSprite(sprite, matPal, updateVisuals);   // 0x007f97ec
        fl.clr[0] = (unsigned char)materialColor;
        fl.clr[2] = (unsigned char)(materialColor >> 16);
        fl.clr[1] = (unsigned char)(materialColor >> 8);
        if (materialColor == 0) { fl.clr[2] |= -1; fl.clr[1] |= -1; fl.clr[0] |= -1; }
        int n2 = _imp__s3dGetNumMaterialPaletteEntries(World, specialHeadType);   // 0x007f983c
        fl.n = n2;
        j = 0;
        if (n2 <= 0) goto L_post2;
        do {
            int entry = s3dGetMaterialPaletteEntry(World, specialHeadType, j);   // 0x007f9838
            _imp__t3dGetObjectTag(entry, tintTag);   // 0x007f9a20
            if ((_strnicmp(tintTag + 2, "FHE00", 5) == 0 && tintTag[8] == '2')  // 0x005d6660; 0x00603c58
                || ((short)(entity)->Race == RACE_ERUDITE && strncmp(tintTag, "CLKER", 5) == 0)) {  // 0x005c87b0; 0x00603c50
                if (fl.armorFlag == 1) *(int*)(entry + 0x14) = 0x80000002;
                else *(int*)(entry + 0x14) = 0;
            }
            if ((short)(entity)->Race == RACE_BARBARIAN) {
                if (_strnicmp(tintTag, "BAMHE0003", 9) == 0  // 0x005d6660; 0x00603c44
                    || _strnicmp(tintTag, "BAMHE0004", 9) == 0  // 0x005d6660; 0x00603c38
                    || _strnicmp(tintTag, "CHAIN01", 7) == 0)  // 0x005d6660; 0x00603c30
                    s3dSetMaterialPaletteEntryTint(World, specialHeadType, j, fl.clr);   // 0x007f9874
            } else {
                if (_strnicmp(tintTag, "HELM", 4) == 0  // 0x005d6660; 0x00603c28
                    || _strnicmp(tintTag, "CHAIN", 5) == 0)  // 0x005d6660; 0x00603c20
                    s3dSetMaterialPaletteEntryTint(World, specialHeadType, j, fl.clr);   // 0x007f9874
            }
            j++;
        } while (j < fl.n);
    }
L_post2:
    if (armorType != fl.numSkins) {
        entity->SetArmorType(0, (unsigned char)fl.savedArmorType); // 0x0052003c
        entity->EquipmentMaterialColor[0] = materialColor;
        return 1;
    }
    return 0;

    }

L_post1:
    if (armorType == fl.numSkins) return 0;
    entity->SetArmorType(0, (unsigned char)fl.savedArmorType); // 0x0052003c
    entity->EquipmentMaterialColor[0] = materialColor;
    if (InfravisionOn != 0) {
        int t2 = entity->BodyType;
        if (t2 != 8 && t2 != BODYTYPE_UNDEAD && t2 != BODYTYPE_CONSTRUCT && t2 != BODYTYPE_VAMPYRE)   // a body type without a client text (GetBodyTypeDesc names none): stays a number
            SetPlayerConstantAmbient(entity, (T3D_RGB*)&InfravisionRed);
    }
L_ret1:
    return 1;

}
#pragma optimize("y", on)
