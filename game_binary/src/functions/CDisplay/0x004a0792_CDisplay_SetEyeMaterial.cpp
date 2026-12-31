#include <stdio.h>  // sprintf (the real C runtime header)
#include "EQ_Character.h"   // the constants this file now names
// 0x004a0792 CDisplay_SetEyeMaterial

#include "CDisplay.h"

#include "EQPlayer.h"
#include "EQPMInfo.h"
#include "EQGfx_Dx8.h"   // s3dSetMaterialPaletteEntry



#pragma optimize("y", off)
// 0x004a0792
int CDisplay::SetEyeMaterial(EQPlayer* entity, unsigned char eyeIndex, int eyeColorId)
{
    char buffer[64];

    if (!entity)
        goto fail;
    {
        EQPMInfo* actor = entity->ActorInfo;
        if (!actor)
            goto fail;
        int sub = (int)actor->Prototype;
        if (!sub)
            goto fail;
        if (*(char*)(sub + 0x3b0) == 0)
            goto fail;
        if (actor->DefaultEyeMaterial[1] < 0)
            goto fail;
        if (eyeColorId == 0xff)
            goto fail;
        int tex = (int)actor->ModelInfo;
        if (!tex)
            goto fail;
        int a = _imp__s3dGetSkinAttachedToHierarchicalSprite(0, tex);   // 0x007f9848
        if (!a)
            goto fail;
        int handle = _imp__s3dGetDMSpriteMaterialPalette(a);   // 0x007f9834
        if (!handle)
            goto fail;

        int eyeMat = eyeColorId;
        int eyeVal;
        if (eyeIndex != 0) {
            char bf = entity->GetBaseFaceNbr(-1, 0); // 0x005203e6
            if ((entity->Race == RACE_HUMAN && entity->Gender == GENDER_MALE && bf == 3) ||
                (entity->Race == RACE_BARBARIAN && entity->Gender == GENDER_MALE && bf == 6)) {
                eyeMat = 0xd1;
            } else if ((entity->Race == RACE_DWARF && entity->Gender == GENDER_MALE && bf == 5) ||
                       (entity->Race == RACE_BARBARIAN && entity->Gender == GENDER_MALE && bf == 4)) {
                eyeMat = 0xcf;
            }
            eyeVal = entity->ActorInfo->DefaultEyeMaterial[1];
        } else {
            eyeVal = entity->ActorInfo->DefaultEyeMaterial[0];
        }

        int lim = _imp__s3dGetNumMaterialPaletteEntries(World, handle);   // 0x007f983c
        if (eyeVal < 0)
            goto fail;
        if (eyeVal >= lim)
            goto fail;

        int val = eyeMat;
        switch (entity->Race) {
        case RACE_DARK_ELF:   val = eyeMat + 0x14; break;
        case RACE_TROLL:   val = eyeMat + 0x64; break;
        case RACE_OGRE:  val = eyeMat + 0x50; break;
        case RACE_IKSAR: val = eyeMat + 0x28; break;
        case RACE_VAH_SHIR: val = eyeMat + 0x3c; break;
        }

        sprintf(buffer, "CHR_EYE%03d_MDF", val);  // 0x005c5f6c; 0x00603bdc
        int h2 = _imp__t3dGetPointerFromDictionary(World, buffer);   // 0x007f9a24
        if (h2) {
            s3dSetMaterialPaletteEntry(World, handle, eyeVal, h2);   // 0x007f9870
            if (eyeIndex != 0)
                entity->EyeColor2 = (char)eyeMat;
            else
                entity->EyeColor1 = (char)eyeMat;
            return 1;
        }
    }
fail:
    return 0;
}
#pragma optimize("", on)
