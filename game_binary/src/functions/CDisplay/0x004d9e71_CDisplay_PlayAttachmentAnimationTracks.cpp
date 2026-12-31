#include <string.h>  // strcpy, strlen, strcmp, strncmp (the real C runtime header)
// 0x004d9e71 CDisplay_PlayAttachmentAnimationTracks
// Mac (__ZN8CDisplay29PlayAttachmentAnimationTracksEP8EQPlayeriiiifih) and PPC name it as our code does; the label said UpdateAttachmentAnimations.
#include "CDisplay.h"
#include "EQMisc.h"   // strncpy_terminated 0x004ef43b
#include "EQPlayer.h"
#include "EQPMInfo.h"
#pragma optimize("y", off)


// direct calls

// indirect calls (t3d function pointers)
#include "EQGfx_Dx8.h"   // t3dGetObjectTag, t3dGetHierarchicalSpriteDefinition, t3dGetDagSprite, t3dGetHierarchicalSpriteDefinitionNumDags, t3dGetHierarchicalSpriteDagByIndex, t3dSetDagSpeed, t3dSetDagReverse, t3dSetDagPendingSpeed, t3dSetDagPendingReverse, t3dGetWorldTime, t3dDagFadeToNewTrack, t3dSetDagPendingOneCycle, t3dSetDagPendingInterpolate, t3dSetDagTrack, t3dRestartDagFromThisTime, t3dGetDagDynamic, t3dGetCurrentDagFrameTransform, t3dSetDagDynamic, t3dSetCurrentDagFrameTransformation, t3dSetDagOneCycle, t3dSetDagInterpolate

struct AnimPathWork {
    char tagTempBuffer[3];
    char compareBuffer[125];
    char objectTag[6];
    char tagBuffer[122];
    char objectTagBuffer[128];
};

struct NH { unsigned int nodeIndex; int hasTransition; };
struct TP { int s; int t; };
struct MS { int modelPtr; int sourceNameLength; int animationContext; int targetNameLength; };
struct PS { int* spritePtr; unsigned int spriteNodeCount; };
struct AnimFloats { float x; float y; float z; float w; };



// 0x004d9e71
void CDisplay::PlayAttachmentAnimationTracks(EQPlayer* entity, int currentAnimationId, int targetAnimationId,
                            int shouldLoop, int blendDirection, float animationSpeed,
                            int useBlending, unsigned char animationVariant)
{
    AnimPathWork work;
    char targetAnimationPath[128];
    char sourceAnimationPath[128];
    int attachmentNodes[8];
    MS ms;
    float scale[3];
    unsigned int maxAttachments;
    PS ps;
    AnimFloats h;
    unsigned int attachmentIndex;
    TP tp;
    NH nh;
    EQPMInfo* model = entity->ActorInfo;
    nh.hasTransition = 0;
    attachmentNodes[0] = (int)(model)->DagRightPoint;
    attachmentNodes[1] = (int)(model)->DagLeftPoint;
    attachmentNodes[2] = (int)(model)->DagHairPoint;
    attachmentNodes[3] = (int)(model)->DagBeardPoint;
    attachmentNodes[4] = (int)(model)->DagTunicPoint;
    attachmentNodes[5] = (int)(model)->DagPelvisPoint;
    attachmentNodes[6] = (int)(model)->DagChestPoint;
    attachmentNodes[7] = (int)(model)->DagHead;
    ms.modelPtr = (int)(model)->Prototype;
    char attachCountFlag = *(char*)(ms.modelPtr + 0x3b0);
    if (attachCountFlag == 1)
        maxAttachments = 8;
    else
        maxAttachments = 2;

    for (attachmentIndex = 0; attachmentIndex < maxAttachments; attachmentIndex++) {
        int node = attachmentNodes[attachmentIndex];
        if (node == 0) continue;
        if (attachmentIndex == 1 && currentAnimationId == 5) continue;
        ps.spritePtr = (int*)t3dGetDagSprite(node);   // 0x007f99fc
        if (*ps.spritePtr != 0x14) continue;
        ms.animationContext = t3dGetWorldTime(World);   // 0x007f9a50
        ps.spriteNodeCount = t3dGetHierarchicalSpriteDefinitionNumDags(t3dGetHierarchicalSpriteDefinition((int)ps.spritePtr));   // 0x007f9a10; 0x007f9a1c
        if (ps.spriteNodeCount < 1) continue;
        targetAnimationPath[0] = 0;

        if (attachmentIndex > 1) {
            if (attachmentIndex <= 7) {
            int a = *(int*)(ms.modelPtr + 0x30 + currentAnimationId * 4);
            if (a == 0) return;
            if (*(int*)(ms.modelPtr + 0x30 + targetAnimationId * 4) == 0) return;
            int rec = *(int*)(a + ((unsigned int)*(unsigned char*)(a + 0x1220) + (unsigned int)animationVariant * 0x91) * 4);
            if (rec == 0) continue;
            strncpy_terminated(sourceAnimationPath, *(char**)(rec + 8), 7);   // 0x004ef43b
            nh.hasTransition = 1;
            int b = *(int*)(ms.modelPtr + 0x30 + targetAnimationId * 4);
            int rec2 = *(int*)(b + ((unsigned int)*(unsigned char*)(b + 0x1220) + (unsigned int)animationVariant * 0x91) * 4);
            if (rec2 != 0) {
                strncpy_terminated(targetAnimationPath, *(char**)(rec2 + 8), 7);   // 0x004ef43b
            }
            }
        } else {
            if (currentAnimationId == 6 && attachmentIndex == 1) {
                strcpy(sourceAnimationPath, AnimationLabels[5]);  // 0x005c63c0
            } else {
                strcpy(sourceAnimationPath, AnimationLabels[currentAnimationId]);  // 0x005c63c0
            }
            nh.hasTransition = 0;
        }

        ms.sourceNameLength = strlen(sourceAnimationPath);  // 0x005c69d0
        ms.targetNameLength = strlen(targetAnimationPath);  // 0x005c69d0

        for (nh.nodeIndex = 1; nh.nodeIndex < ps.spriteNodeCount; nh.nodeIndex++) {
            int dagNode = t3dGetHierarchicalSpriteDagByIndex((int)ps.spritePtr, nh.nodeIndex);   // 0x007f9a08
            if (dagNode == 0) continue;

            if (nh.hasTransition != 0) {
                t3dGetObjectTag(dagNode, work.objectTag);   // 0x007f9a20
                strcpy(sourceAnimationPath + ms.sourceNameLength, work.tagBuffer);  // 0x005c63c0
                strcpy(targetAnimationPath + ms.targetNameLength, work.tagBuffer);  // 0x005c63c0
                strcpy(work.objectTagBuffer, work.tagBuffer);  // 0x005c63c0
            } else {
                t3dGetObjectTag(dagNode, work.objectTag);   // 0x007f9a20
                strcpy(sourceAnimationPath + ms.sourceNameLength, work.objectTag);  // 0x005c63c0
                strcpy(targetAnimationPath + ms.sourceNameLength, work.objectTag);  // 0x005c63c0
                strcpy(work.objectTagBuffer, work.objectTag);  // 0x005c63c0
            }
            int length = strlen(targetAnimationPath);  // 0x005c69d0
            char* sourcePath = sourceAnimationPath;
            int k = 3;
            if (length < 3) length = 0;
            strcpy(sourcePath - k + strlen(sourcePath), "TRACK");  // 0x005c69d0; 0x005c63c0; 0x00609244
            strcpy(targetAnimationPath + length, "TRACK");  // 0x005c63c0; 0x00609244
            tp.s = _imp__t3dGetPointerFromDictionary(World, sourceAnimationPath);   // 0x007f9a24
            tp.t = _imp__t3dGetPointerFromDictionary(World, targetAnimationPath);   // 0x007f9a24

            if (tp.s == 0 && nh.nodeIndex == 1 && nh.hasTransition == 0) {
                strcpy(sourceAnimationPath, AnimationLabels[0]);  // 0x005c63c0
                length = strlen(sourceAnimationPath);  // 0x005c69d0
                t3dGetObjectTag(dagNode, sourceAnimationPath + length);   // 0x007f9a20
                strcpy(sourcePath - k + strlen(sourcePath), "TRACK");  // 0x005c69d0; 0x005c63c0; 0x00609244
                tp.s = _imp__t3dGetPointerFromDictionary(World, sourceAnimationPath);   // 0x007f9a24
            }

            if (tp.t == 0 && nh.nodeIndex == 1 && nh.hasTransition == 0) {
                    strcpy(targetAnimationPath, AnimationLabels[0]);  // 0x005c63c0
                    length = strlen(targetAnimationPath);  // 0x005c69d0
                    t3dGetObjectTag(dagNode, targetAnimationPath + length);   // 0x007f9a20
                    strcpy(targetAnimationPath - k + strlen(targetAnimationPath), "TRACK");  // 0x005c69d0; 0x005c63c0; 0x00609244
                    tp.t = _imp__t3dGetPointerFromDictionary(World, targetAnimationPath);   // 0x007f9a24
            }
            if (nh.hasTransition == 0) goto assign_block;

        match_chain:
            if (tp.s != tp.t && tp.t != 0) {
                if (strncmp(work.objectTagBuffer, "CHCHEST_", 8) == 0) {  // 0x005c87b0; 0x0060920c
                    tp.s = tp.t;
                } else {
                    if (strncmp(work.objectTagBuffer, "CH", 2) == 0 ||  // 0x005c87b0; 0x00603ca0
                        strncmp(work.objectTagBuffer, "HE", 2) == 0) {  // 0x005c87b0; 0x00609208
                    if (t3dGetDagDynamic((int)entity->ActorInfo->DagChest2) != 0) {   // 0x007f9b18
                        tp.t = (int)entity->ActorInfo->DagChest2;
                        t3dGetObjectTag(tp.t, work.tagTempBuffer);   // 0x007f9a20
                        if (strcmp(work.compareBuffer, work.tagBuffer) == 0) {  // 0x005c6940
                            t3dGetCurrentDagFrameTransform(tp.t, &h.y, &h.z, &h.x, &h.w, scale);   // 0x007f99ec
                            t3dSetDagDynamic(dagNode, 1);   // 0x007f9b1c
                            t3dSetCurrentDagFrameTransformation(dagNode, h.y, h.z, h.x, h.w, scale);   // 0x007f9af0
                            continue;
                        }
                        tp.t = (int)entity->ActorInfo->DagChest1;
                        t3dGetObjectTag(tp.t, work.tagTempBuffer);   // 0x007f9a20
                        if (strcmp(work.compareBuffer, work.tagBuffer) == 0) {  // 0x005c6940
                            t3dGetCurrentDagFrameTransform(tp.t, &h.y, &h.z, &h.x, &h.w, scale);   // 0x007f99ec
                            t3dSetDagDynamic(dagNode, 1);   // 0x007f9b1c
                            t3dSetCurrentDagFrameTransformation(dagNode, h.y, h.z, h.x, h.w, scale);   // 0x007f9af0
                            continue;
                        }
                        {
                        int obj = (int)entity->ActorInfo->DagHeadPoint;
                        t3dGetObjectTag(obj, work.tagTempBuffer);   // 0x007f9a20
                        if (strcmp(work.compareBuffer, work.tagBuffer) != 0) goto set_flag_off;  // 0x005c6940
                        t3dGetCurrentDagFrameTransform(obj, &h.y, &h.z, &h.x, &h.w, scale);   // 0x007f99ec
                        t3dSetDagDynamic(dagNode, 1);   // 0x007f9b1c
                        t3dSetCurrentDagFrameTransformation(dagNode, h.y, h.z, h.x, h.w, scale);   // 0x007f9af0
                        continue;
                        }
                    }
                set_flag_off:
                    t3dSetDagDynamic(dagNode, 0);   // 0x007f9b1c
                } else {
                    if (strncmp(work.objectTagBuffer, "FA", 2) != 0 &&  // 0x005c87b0; 0x00603ca8
                        strncmp(work.objectTagBuffer, "BI", 2) != 0 &&  // 0x005c87b0; 0x006091fc
                        strncmp(work.objectTagBuffer, "FI", 2) != 0 &&  // 0x005c87b0; 0x00609204
                        strncmp(work.objectTagBuffer, "FO", 2) != 0 &&  // 0x005c87b0; 0x00609200
                        strncmp(work.objectTagBuffer, "NE", 2) != 0 &&  // 0x005c87b0; 0x006091f8
                        strncmp(work.objectTagBuffer, "HI", 2) != 0) {  // 0x005c87b0; 0x006091b4
                        tp.s = tp.t;
                    }
                }
                }
            }

        assign_block:
            if (tp.s != 0) {
                if (useBlending != 0) {
                    t3dDagFadeToNewTrack(dagNode, tp.s, World, 100);   // 0x007f98e0
                    t3dSetDagPendingOneCycle(dagNode, shouldLoop);   // 0x007f9b00
                    t3dSetDagPendingInterpolate(dagNode, 1);   // 0x007f9afc
                    t3dSetDagPendingSpeed(dagNode, animationSpeed);   // 0x007f9b08
                    t3dSetDagPendingReverse(dagNode, blendDirection);   // 0x007f9b04
                } else {
                    t3dSetDagTrack(dagNode, tp.s);   // 0x007f9b20
                    t3dRestartDagFromThisTime(dagNode, ms.animationContext);   // 0x007f9aac
                    t3dSetDagOneCycle(dagNode, shouldLoop);   // 0x007f9af8
                    t3dSetDagInterpolate(dagNode, 1);   // 0x007f9af4
                    t3dSetDagSpeed(dagNode, animationSpeed);   // 0x007f9b10
                    t3dSetDagReverse(dagNode, blendDirection);   // 0x007f9b0c
                }
            }
        }
    }
}
#pragma optimize("", on)
