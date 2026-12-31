#include <stdio.h>  // sprintf (the real C runtime header)
#include <string.h>  // strcmp (the real C runtime header)
// 0x004a2702 CDisplay::SwapBody

#include "CDisplay.h"



#include "EQPlayer.h"
#include "EQPMInfo.h"
#include "EQGfx_Dx8.h"   // s3dGetNumSkinsAttachedToHierarchicalSprite, t3dGetPointerFromDictionary, s3dGetSkinAttachedToHierarchicalSprite, ...



// 0x004a2702 CDisplay::SwapBody
// 0x004a2702
int CDisplay::SwapBody(EQPlayer* entity, int sourceBodyIndex, int targetBodyIndex)
{
    int* p;
    int dag;
    if (entity != 0 &&
        (p = (int*)entity->ActorInfo) != 0 &&
        (int)((EQPMInfo*)p)->ActorInstance != 0 &&
        (dag = (int)((EQPMInfo*)p)->ModelInfo) != 0 &&
        s3dGetNumSkinsAttachedToHierarchicalSprite(dag) >= 1)   // 0x007f9844
    {
        if (sourceBodyIndex == targetBodyIndex) return 1;

        char actorTag[16];
        entity->GetActorTag(actorTag); // 0x0050845d

        char sourceName[64];
        char targetName[64];
        char currentTag[64];

        if (targetBodyIndex != 0)
            sprintf(sourceName, "%s%02d_DMSPRITEDEF",actorTag, targetBodyIndex);  // 0x005c5f6c; 0x00603cc8
        else
            sprintf(sourceName, "%s_DMSPRITEDEF", actorTag);  // 0x005c5f6c; 0x00603cb8

        int result = t3dGetPointerFromDictionary(World, sourceName);   // 0x007f9a24
        if (result != 0) {
            if (sourceBodyIndex != 0)
                sprintf(targetName, "%s%02d_DMSPRITEDEF",actorTag, sourceBodyIndex);  // 0x005c5f6c; 0x00603cc8
            else
                sprintf(targetName, "%s_DMSPRITEDEF", actorTag);  // 0x005c5f6c; 0x00603cb8

            int numSkins = (int)s3dGetNumSkinsAttachedToHierarchicalSprite(dag);   // 0x007f9844
            int skinIndex;
            for (skinIndex = 0; skinIndex < numSkins; skinIndex++) {
                int skinHandle = s3dGetSkinAttachedToHierarchicalSprite(skinIndex, dag);   // 0x007f9848
                int sd = s3dGetDMSpriteDefinition(skinHandle);   // 0x007f9830
                t3dGetObjectTag(sd, currentTag);   // 0x007f9a20
                if (strcmp(targetName, currentTag) == 0) {  // 0x005c6940
                    int r3 = s3dGetDMSpriteMaterialPalette(skinHandle);   // 0x007f9834
                    int r4 = s3dCreateDMSprite(World, result, 0);   // 0x007f9800
                    if (r4 == 0) return -1;
                    s3dSetDMSpriteMaterialPalette(r4, r3);   // 0x007f9868
                    s3dDetachSkinFromHierarchicalSprite(World, skinIndex, dag);   // 0x007f9818
                    s3dAttachSkinToHierarchicalSprite(dag, r4, -1);   // 0x007f97ec
                    break;
                }
            }
            return (skinIndex != numSkins);
        }
    }
    return 0;
}
