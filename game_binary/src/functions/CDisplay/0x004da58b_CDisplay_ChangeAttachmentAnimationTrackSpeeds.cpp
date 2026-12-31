#include "EQGfx_Dx8.h"   // t3dGetHierarchicalSpriteDefinition, t3dGetHierarchicalSpriteDefinitionNumDags, t3dDagHasPendingTrack, t3dSetDagSpeed, t3dSetDagReverse, t3dSetDagPendingSpeed, t3dSetDagPendingReverse
// 0x004da58b CDisplay_ChangeAttachmentAnimationTrackSpeeds
// Mac and PPC name it, CDisplay::ChangeAttachmentAnimationTrackSpeeds(EQPlayer*, int, float), the same signature; ours was
// UpdateAttachedAnimationParameters. It walks the player's seven attachment points.
// 279 bytes, __stdcall (RET 12)



#pragma optimize("y", off)
#include "CDisplay.h"
#include "EQPlayer.h"
#include "EQPMInfo.h"
// 0x004da58b
void CDisplay::ChangeAttachmentAnimationTrackSpeeds(EQPlayer* entity, int loopFlag, float animSpeed)  // 0x004da58b
{
    int sprite[8];
    int spriteCount;
    unsigned int count;

    EQPMInfo* data = entity->ActorInfo;
    sprite[0] = (int)(data)->DagRightPoint;
    sprite[1] = (int)(data)->DagLeftPoint;
    sprite[2] = (int)(data)->DagHairPoint;
    sprite[3] = (int)(data)->DagBeardPoint;
    sprite[4] = (int)(data)->DagTunicPoint;
    sprite[5] = (int)(data)->DagPelvisPoint;
    sprite[6] = (int)(data)->DagChestPoint;
    sprite[7] = (int)(data)->DagHead;

    char b = *(char*)((int)(data)->Prototype + 0x3b0);
    if (b == 1)
        count = 8;
    else
        count = 2;

    unsigned int idx;
    for (idx = 0; idx < count; idx++) {
        if (sprite[idx] != 0) {
            int dagSprite = _imp__t3dGetDagSprite(sprite[idx]);   // 0x007f99fc
            if (*(int*)dagSprite == 0x14) {
                int hd = t3dGetHierarchicalSpriteDefinition(dagSprite);   // 0x007f9a10
                spriteCount = t3dGetHierarchicalSpriteDefinitionNumDags(hd);   // 0x007f9a1c
                unsigned int i = 1;
                if (i < (unsigned int)spriteCount) {
                    do {
                        int dag = _imp__t3dGetHierarchicalSpriteDagByIndex(dagSprite, i);   // 0x007f9a08
                        if (dag != 0) {
                            int isHier = t3dDagHasPendingTrack(dag);   // 0x007f98e4
                            if (isHier == 0) {
                                t3dSetDagSpeed(dag, animSpeed);   // 0x007f9b10
                                t3dSetDagReverse(dag, loopFlag);   // 0x007f9b0c
                            } else {
                                t3dSetDagPendingSpeed(dag, animSpeed);   // 0x007f9b08
                                t3dSetDagPendingReverse(dag, loopFlag);   // 0x007f9b04
                            }
                        }
                        i++;
                    } while (i < (unsigned int)spriteCount);
                }
            }
        }
    }
}
#pragma optimize("", on)
