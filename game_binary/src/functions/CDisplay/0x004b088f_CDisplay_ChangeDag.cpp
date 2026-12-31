extern int g_0x00605228;
#include "EQGfx_Dx8.h"   // s3dDetachSkinFromHierarchicalSprite, s3dDuplicateDMSprite, s3dSetDMSpriteMaterialPalette, s3dAttachSkinToHierarchicalSprite, t3dSetDagSprite, s3dCreateDMSprite, t3dCreateHierarchicalSprite, t3dGetHierarchicalSpriteDefinitionBoundingRadius, t3dSetHierarchicalSpriteDefinitionBoundingRadius, t3dDestroyHierarchicalSprite, s3dDestroyDMSprite

// 0x004b088f CDisplay_ChangeDag

#include "CDisplay.h"
extern "C" int strncmp(const char*, const char*, unsigned int);
extern "C" int atoi(const char*);
extern "C" int sprintf(char*, const char*, ...);
extern "C" int strcmp(const char*, const char*);

extern "C" {
    __declspec(selectany) int g_0x00605054 = 0x5449;
}




#pragma optimize("y", off)
// 0x004b088f
int CDisplay::ChangeDag(int dagNodeId, char* spriteFileName)
{
    int spriteHandle;
    int* existingDagSprite;
    int lookupResult;
    int itemId;
    char spritePath[128];
    int sharedMaterialPalette;
    int skinDagLinkIndex;
    unsigned int totalSkinsAttached;
    unsigned int skinIndex;
    int processedSkinHandle;
    int skinMaterialPalette;

    int zero = 0;
    spriteHandle = zero;

    if (dagNodeId == zero) {
        goto done_zero;
    }

    existingDagSprite = (int*)_imp__t3dGetDagSprite(dagNodeId);   // 0x007f99fc

    if (spriteFileName != 0) {
        if (strncmp(spriteFileName, (char*)&g_0x00605054, 2) == 0) {
            itemId = atoi(spriteFileName + 2);
        } else {
            itemId = 0;
        }

        sprintf(spritePath, "%s_HS_DEF", spriteFileName);   // 0x0060522c

        int (__cdecl *dictLookup)(int, const char*) = _imp__t3dGetPointerFromDictionary;  // 0x007f9a24
        lookupResult = dictLookup(World, spritePath);

        if (lookupResult == 0) {
            sprintf(spritePath, "%s_DMSPRITEDEF", spriteFileName);   // 0x00603cb8
            int compResult = dictLookup(World, spritePath);
            spriteHandle = 0;
            if (compResult != 0) {
                spriteHandle = s3dCreateDMSprite(World, compResult, 0);   // 0x007f9800
                if (!(itemId < 1000)) {
                    int matPal = _imp__s3dGetDMSpriteMaterialPalette(spriteHandle);   // 0x007f9834
                    int dupPal = _imp__s3dDuplicateMaterialPalette(World, matPal);   // 0x007f9824
                    s3dSetDMSpriteMaterialPalette(spriteHandle, dupPal);   // 0x007f9868
                }
            }
        } else {
            sharedMaterialPalette = 0;
            spriteHandle = t3dCreateHierarchicalSprite(World, lookupResult, 0);   // 0x007f98c0
            if (spriteHandle == 0) {
                goto done_zero;
            }
            if (!(itemId < 1000)) {
                totalSkinsAttached = _imp__s3dGetNumSkinsAttachedToHierarchicalSprite(spriteHandle);   // 0x007f9844
                skinIndex = 0;
                if (totalSkinsAttached > 0) {
                    do {
                        skinDagLinkIndex = _imp__s3dGetSkinAttachedToHierarchicalSpriteLinkUpdatesToDAGIndex(skinIndex, spriteHandle);   // 0x007f984c
                        processedSkinHandle = _imp__s3dGetSkinAttachedToHierarchicalSprite(skinIndex, spriteHandle);   // 0x007f9848
                        if (skinIndex == 0) {
                            skinMaterialPalette = _imp__s3dGetDMSpriteMaterialPalette(processedSkinHandle);   // 0x007f9834
                            sharedMaterialPalette = _imp__s3dDuplicateMaterialPalette(World, skinMaterialPalette);   // 0x007f9824
                        }
                        processedSkinHandle = s3dDuplicateDMSprite(World, processedSkinHandle, 0);   // 0x007f9820
                        s3dDetachSkinFromHierarchicalSprite(World, skinIndex, spriteHandle);   // 0x007f9818
                        s3dAttachSkinToHierarchicalSprite(spriteHandle, processedSkinHandle, skinDagLinkIndex);   // 0x007f97ec
                        s3dSetDMSpriteMaterialPalette(processedSkinHandle, sharedMaterialPalette);   // 0x007f9868
                        skinIndex++;
                    } while (skinIndex < totalSkinsAttached);
                }
            }

            if (strcmp(spriteFileName, (char*)&g_0x00605228) == 0) {
                float scaleVal = t3dGetHierarchicalSpriteDefinitionBoundingRadius(lookupResult);   // 0x007f9a14
                if (scaleVal != 3.0f) {   // 0x005e8594
                    t3dSetHierarchicalSpriteDefinitionBoundingRadius(lookupResult, 3.0f);   // 0x007f9b38; 0x005e8594
                }
            }
        }
    }

    t3dSetDagSprite(dagNodeId, spriteHandle);   // 0x007f9b14

    {
        int tag = *existingDagSprite;
        switch (tag) {
        case 0x14:
            t3dDestroyHierarchicalSprite(World, (int)existingDagSprite);   // 0x007f9954
            break;
        case 0x48:
            s3dDestroyDMSprite(World, (int)existingDagSprite);   // 0x007f980c
            break;
        }
    }

    return spriteHandle;

done_zero:
    return 0;
}
#pragma optimize("y", on)
