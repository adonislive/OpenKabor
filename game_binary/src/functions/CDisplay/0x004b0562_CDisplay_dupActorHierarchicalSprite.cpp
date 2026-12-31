// 0x004b0562 CDisplay::dupActorHierarchicalSprite member fn, ECX=this, RET 4

#include "CDisplay.h"
typedef unsigned int (__cdecl *Fn1)(int);

#include "EQGfx_Dx8.h"   // t3dGetActorSprite, t3dGetActorDefinition, t3dGetActorDefinitionNumActions, t3dGetActorDefinitionNumLevelsOfDetail, t3dGetHierarchicalSpriteDefinition, t3dGetHierarchicalSpriteDefinitionDefaultInstance, t3dGetHierarchicalSpriteCollisionVolume, t3dDuplicateHierarchicalSprite, t3dSetActorSprite, t3dGetActorCollisionVolumeType, t3dGetActorCollisionVolume, t3dSetActorCollisionVolume, t3dDestroyVolume, s3dGetNumSkinsAttachedToHierarchicalSprite, s3dDetachSkinFromHierarchicalSprite, s3dGetSkinAttachedToHierarchicalSprite, s3dGetSkinAttachedToHierarchicalSpriteLinkUpdatesToDAGIndex, s3dDuplicateDMSprite, s3dGetDMSpriteMaterialPalette, s3dDuplicateMaterialPalette, s3dSetDMSpriteMaterialPalette, s3dAttachSkinToHierarchicalSprite

int __cdecl fdebug(const char* fmt, ...);   // definer's C++ declaration; 0x00564b10



// 0x004b0562
int CDisplay::dupActorHierarchicalSprite(int actorInstance)
{
    int actorDefinition;
    unsigned int numActions;
    int duplicatedSprite;
    int materialPalette;
    unsigned int actionIndex;
    unsigned int numLevelsOfDetail;
    unsigned int lodIndex;
    int actorSprite;
    int spriteDefinition;
    int defaultInstance;
    int collisionVolume;
    int oldCollisionVolume;
    Fn1 getNumSkins;
    unsigned int numSkins;
    unsigned int skinIndex;
    int dagIndex;
    int spriteHandle;
    int skinSprite;

    actorDefinition = t3dGetActorDefinition(actorInstance);   // 0x007f99b8
    numActions = t3dGetActorDefinitionNumActions(actorDefinition);   // 0x007f99c0
    duplicatedSprite = 0;
    materialPalette = 0;
    for (actionIndex = 0; actionIndex < numActions; actionIndex++) {
        numLevelsOfDetail = t3dGetActorDefinitionNumLevelsOfDetail(actorDefinition, actionIndex);   // 0x007f99c4
        for (lodIndex = 0; lodIndex < numLevelsOfDetail; lodIndex++) {
            actorSprite = t3dGetActorSprite(actorInstance, actionIndex, lodIndex);   // 0x007f99cc
            if (actorSprite == 0) {
                fdebug((const char*)((int)"ERROR: pSprite is NULL in dupActorHierarchicalSprite() (%s)!\n"), *(int*)(actorDefinition + 8));   // 0x00564b10; 0x006051dc
                return 0;
            }
            if (*(int*)actorSprite == 0x14) {
                spriteDefinition = t3dGetHierarchicalSpriteDefinition(actorSprite);   // 0x007f9a10
                if (spriteDefinition == 0) {
                    fdebug((const char*)((int)"ERROR: myHSpriteDef is NULL in dupActorHierarchicalSprite() (%s)!\n"), *(int*)(actorDefinition + 8));   // 0x00564b10; 0x00605198
                    return 0;
                }
                defaultInstance = t3dGetHierarchicalSpriteDefinitionDefaultInstance(spriteDefinition);   // 0x007f9a18
                if (defaultInstance == 0) {
                    fdebug((const char*)((int)"ERROR: myHSprite is NULL in dupActorHierarchicalSprite() (%s)!\n"), *(int*)(actorDefinition + 8));   // 0x00564b10; 0x00605158
                    return 0;
                }
                collisionVolume = t3dGetHierarchicalSpriteCollisionVolume(defaultInstance);   // 0x007f9a04
                duplicatedSprite = t3dDuplicateHierarchicalSprite(World, actorSprite, collisionVolume);   // 0x007f9978
                if (duplicatedSprite == 0) {
                    fdebug((const char*)((int)"ERROR: pNewSprite is NULL in dupActorHierarchicalSprite() (%s) pcol = %08x, coldt = %u, world = %08x!\n"), *(int*)(actorDefinition + 8), collisionVolume, *(int*)collisionVolume, World);   // 0x00564b10; 0x006050f0
                    return 0;
                }
                t3dSetActorSprite(actorInstance, actionIndex, lodIndex, duplicatedSprite);   // 0x007f9acc
                if (t3dGetActorCollisionVolumeType(actorInstance) == 0) {   // 0x007f99b4
                    oldCollisionVolume = t3dGetActorCollisionVolume(actorInstance);   // 0x007f99b0
                    if (t3dSetActorCollisionVolume(World, actorInstance, collisionVolume) == 0) {   // 0x007f9abc
                        t3dDestroyVolume(World, oldCollisionVolume);   // 0x007f996c
                    }
                }
                getNumSkins = s3dGetNumSkinsAttachedToHierarchicalSprite;   // 0x007f9844
                numSkins = getNumSkins(duplicatedSprite);
                while (numSkins > 0) {
                    s3dDetachSkinFromHierarchicalSprite(World, 0, duplicatedSprite);   // 0x007f9818
                    numSkins = getNumSkins(duplicatedSprite);
                }
                for (skinIndex = 0; skinIndex < s3dGetNumSkinsAttachedToHierarchicalSprite(defaultInstance); skinIndex++) {   // 0x007f9844
                    spriteHandle = s3dGetSkinAttachedToHierarchicalSprite(skinIndex, defaultInstance);   // 0x007f9848
                    dagIndex = s3dGetSkinAttachedToHierarchicalSpriteLinkUpdatesToDAGIndex(skinIndex, defaultInstance);   // 0x007f984c
                    skinSprite = s3dDuplicateDMSprite(World, spriteHandle, 0);   // 0x007f9820
                    if (skinIndex == 0) {
                        spriteHandle = s3dGetDMSpriteMaterialPalette(spriteHandle);   // 0x007f9834
                        materialPalette = s3dDuplicateMaterialPalette(World, spriteHandle);   // 0x007f9824
                    }
                    s3dSetDMSpriteMaterialPalette(skinSprite, materialPalette);   // 0x007f9868
                    s3dAttachSkinToHierarchicalSprite(duplicatedSprite, skinSprite, dagIndex);   // 0x007f97ec
                }
            }
        }
    }
    return duplicatedSprite;
}
