// 0x0049f248 CDisplay_SwapNPCMaterials [recovery]

#include <stdio.h>  // sprintf (the real C runtime header)
#include "EQ_Character.h"   // the constants this file now names
#include <string.h>  // strcpy, strlen (the real C runtime header)
#include "CDisplay.h"



#include "EQPlayer.h"
#include "EQPMInfo.h"
#include "EQGfx_Dx8.h"   // s3dGetNumSkinsAttachedToHierarchicalSprite, s3dGetSkinAttachedToHierarchicalSprite, s3dGetDMSpriteMaterialPalette, ...



// 0x0049f248
int CDisplay::SwapNPCMaterials(EQPlayer* entity)
{
    char materialTagBuffer[64];
    char materialTag[64];
    char actorTag[16];
    char textureIndexStr[4];
    int  palette;
    int  dagPtr;
    int* actorInfo;

    if (entity != 0 && (actorInfo = (int*)entity->ActorInfo) != 0 && (int)((EQPMInfo*)actorInfo)->ActorInstance != 0) {
        char texIdx = (char)entity->Texture;
        if (texIdx >= 0 && texIdx <= 0x1e) {
            if (entity->Race == RACE_SKELETON && texIdx > 0)
                entity->Texture = 0;
            dagPtr = (int)((EQPMInfo*)actorInfo)->ModelInfo;
            if (dagPtr != 0 && s3dGetNumSkinsAttachedToHierarchicalSprite(dagPtr) >= 1) {   // 0x007f9844
                unsigned int skinCount = s3dGetNumSkinsAttachedToHierarchicalSprite(dagPtr);   // 0x007f9844
                if (skinCount > 1 && entity->HeadTexture >= 0
                    && SwapHead(entity, entity->HeadTexture, 0, 0, 1) == 0
                    && SwapHead(entity, entity->HeadTexture, 1, 0, 1) == 0
                    && SwapHead(entity, entity->HeadTexture, 2, 0, 1) == 0) {
                    SwapHead(entity, entity->HeadTexture, 3, 0, 1);
                }
                entity->GetActorTag(actorTag); // 0x0050845d
                sprintf(textureIndexStr, "%02d", (int)(char)entity->Texture);  // 0x005c5f6c; 0x005fe700
                int handle = s3dGetSkinAttachedToHierarchicalSprite(0, dagPtr);   // 0x007f9848
                palette = s3dGetDMSpriteMaterialPalette(handle);   // 0x007f9834
                int i = 0;
                if (s3dGetNumMaterialPaletteEntries(World, palette) > 0) {   // 0x007f983c
                    do {
                        int entry = s3dGetMaterialPaletteEntry(World, palette, i);   // 0x007f9838
                        t3dGetObjectTag(entry, materialTag);   // 0x007f9a20
                        if (strlen(materialTag) >= 9  // 0x005c69d0
                            && materialTag[0] == actorTag[0]
                            && materialTag[1] == actorTag[1]
                            && materialTag[2] == actorTag[2]
                            && materialTag[5] >= '0' && materialTag[5] <= '9'
                            && materialTag[6] >= '0' && materialTag[6] <= '9'
                            && materialTag[7] >= '0' && materialTag[7] <= '9'
                            && materialTag[8] >= '0' && materialTag[8] <= '9') {
                            strcpy(materialTagBuffer, materialTag);  // 0x005c63c0
                            materialTagBuffer[5] = textureIndexStr[0];
                            materialTagBuffer[6] = textureIndexStr[1];
                            ReplaceMaterial(materialTag, (int)(materialTagBuffer), dagPtr, 0, 0);
                        }
                        i++;
                    } while (i < s3dGetNumMaterialPaletteEntries(World, palette));   // 0x007f983c
                }
                if (InfravisionOn != 0) {
                    int v = entity->BodyType;
                    if (v != 8 && v != BODYTYPE_UNDEAD && v != BODYTYPE_CONSTRUCT && v != BODYTYPE_VAMPYRE)   // a body type without a client text (GetBodyTypeDesc names none): stays a number
                        SetPlayerConstantAmbient(entity, (T3D_RGB*)&InfravisionRed);
                }
                return 1;
            }
        }
    }
    return 0;
}
