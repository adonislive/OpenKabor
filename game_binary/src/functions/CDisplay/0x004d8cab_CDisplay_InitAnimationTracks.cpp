#include <stdio.h>  // sprintf (the real C runtime header)
#include <string.h>  // strlen, strncpy, strcmp, strncmp (the real C runtime header)
struct SpriteMgr { int loadSpriteTrack(int key1, int key2, short trackSlot, short index, unsigned char rowMult, int compareVal); };   // definer's declaration (?loadSpriteTrack@SpriteMgr@@QAEHHHFFEH@Z)
// 0x004d8cab CDisplay_InitAnimationTracks
// Our binary names it: its message below says "actor is NULL in InitAnimationTracks()!". Mac and PPC agree
// (CDisplay::InitAnimationTracks, three arguments). Ours was initializeHierarchicalSprite.
// member function, ECX=this, RET 12, EBP frame, triple-nested

extern "C" char g_0x0060449c[];   // "%s%s" fmt

int __cdecl fdebug(const char* fmt, ...);   // definer's C++ declaration; 0x00564b10

#include "EQGfx_Dx8.h"   // t3dGetActorSprite, t3dGetObjectTag, t3dGetHierarchicalSpriteDefinition, t3dIsHierarchicalSpriteValid, t3dGetHierarchicalSpriteDefinitionNumDags, t3dGetHierarchicalSpriteDagByName, t3dGetHierarchicalSpriteDagByIndex

#include "EQHSprite.h"   // the first argument's class

#include "CDisplay.h"
#include "EQMisc.h"   // strncpy_terminated 0x004ef43b
#include "EQPlayer.h"
#include "EQPMInfo.h"
void CDisplay::InitAnimationTracks(EQHSprite* inst, T3D_tagACTORINSTANCE* actor, EQPlayer* actorData)   // 0x004d8cab
{
    int chestDagIndex = -1;

    char dagFlags[128];
    char tunicPointDagName[128];
    char dagTag[128];
    char formatBuffer[128];
    char trackPath[128];
    char trackPathAlt[128];
    char tagPrefix[128];
    int zero = 0;

    if ((int)actor == zero) {
        fdebug("actor is NULL in InitAnimationTracks()!\n");   // 0x00564b10; 0x00609218
    } else if ((int)actorData != zero && (int)actorData->ActorInfo != zero) {
    int sprite = t3dGetActorSprite((int)actor, zero, zero);   // 0x007f99cc
    if (t3dIsHierarchicalSpriteValid(sprite) != 0) {   // 0x007f9a78

    int spriteDef = t3dGetHierarchicalSpriteDefinition(sprite);   // 0x007f9a10
    inst->spriteDef = spriteDef;
    inst->dagCount = (short)t3dGetHierarchicalSpriteDefinitionNumDags(spriteDef);   // 0x007f9a1c
    strncpy_terminated(tagPrefix, actorData->ActorInfo->ActorDef, 3);   // 0x004ef43b

    if ((int)actorData->ActorInfo->ModelInfo != zero) {
        if ((int)actorData->ActorInfo->DagTunicPoint == zero) {
            sprintf(tunicPointDagName, "%sTUNIC_POINT_DAG", tagPrefix);  // 0x005c5f6c; 0x00604f88
            actorData->ActorInfo->DagTunicPoint = (void*)(t3dGetHierarchicalSpriteDagByName((int)actorData->ActorInfo->ModelInfo, tunicPointDagName));   // 0x007f9a0c
        }
        if ((int)actorData->ActorInfo->DagTunicPoint != zero)
            inst->flag = 1;
    }

    GetAlternateAnimTag((char*)tagPrefix, dagFlags, inst->flag); // 0x004d8065

    int dagNumber = zero;
    while ((short)dagNumber < inst->dagCount) {
        if ((short)dagNumber >= 0x91) return;
        int dagIndex = (short)dagNumber;
        int dag = t3dGetHierarchicalSpriteDagByIndex(sprite, dagIndex);   // 0x007f9a08
        if (t3dGetObjectTag(dag, dagTag) != -0xc2c2) {   // 0x007f9a20
            int n = (short)(strlen(dagTag) - 3);  // 0x005c69d0
            strncpy(tagPrefix, dagTag, n);  // 0x005c6f90
            tagPrefix[n] = 0;
            sprintf(formatBuffer, g_0x0060449c, dagFlags, tagPrefix + 3);  // 0x005c5f6c
            if (strcmp(tagPrefix + 3, "CHCHEST_") == 0) {  // 0x005c6940; 0x0060920c
                inst->slots[dagIndex] = 0;
            } else if (strncmp(tagPrefix + 3, "FA", 2) == 0  // 0x005c87b0; 0x00603ca8
                    || strncmp(tagPrefix + 3, "HE", 2) == 0  // 0x005c87b0; 0x00609208
                    || strncmp(tagPrefix + 3, "FI", 2) == 0  // 0x005c87b0; 0x00609204
                    || strncmp(tagPrefix + 3, "FO", 2) == 0  // 0x005c87b0; 0x00609200
                    || strncmp(tagPrefix + 3, "BI", 2) == 0  // 0x005c87b0; 0x006091fc
                    || strncmp(tagPrefix + 3, "NE", 2) == 0  // 0x005c87b0; 0x006091f8
                    || strncmp(tagPrefix + 3, "HI", 2) == 0) {  // 0x005c87b0; 0x006091b4
                inst->slots[dagIndex] = 1;
            } else if (strncmp(tagPrefix + 3, "CH", 2) == 0) {  // 0x005c87b0; 0x00603ca0
                inst->slots[dagIndex] = 1;
                chestDagIndex = dagIndex;
            } else {
                inst->slots[dagIndex] = 0;
            }

            int j = 0;
            int* trackPtr = inst->trackArray;
            char r;
            unsigned char k;
            do {
                if (inst->flag == 0) goto L_single;
                k = 0;
                do {
                    char letter = k + 0x41;
                    sprintf(trackPath, "%s%c%sTRACK", AnimationLabels[j], letter, tagPrefix);  // 0x005c5f6c; 0x006091ec
                    sprintf(trackPathAlt, "%s%c%sTRACK", AnimationLabels[j], letter, formatBuffer);  // 0x005c5f6c; 0x006091ec
                    r = ((SpriteMgr*)(inst))->loadSpriteTrack((int)(trackPath), (int)(trackPathAlt), dagNumber, j, k, chestDagIndex); // 0x004eecad
                    if (r != 0)
                        *(char*)(*trackPtr + 0x1221) = 1;
                    k++;
                } while (k < 8);
                if (r != 0) goto L_bottom;
L_single:
                sprintf(trackPath, "%s%sTRACK", AnimationLabels[j], tagPrefix);  // 0x005c5f6c; 0x006091e0
                sprintf(trackPathAlt, "%s%sTRACK", AnimationLabels[j], formatBuffer);  // 0x005c5f6c; 0x006091e0
                r = ((SpriteMgr*)(inst))->loadSpriteTrack((int)(trackPath), (int)(trackPathAlt), dagNumber, j, 0, chestDagIndex); // 0x004eecad
                if (r != 0)
                    *(char*)(*trackPtr + 0x1221) = 0;
L_bottom:
                j = j + 1;
                trackPtr = trackPtr + 1;
            } while ((short)j < 0x4f);
        }
        dagNumber = dagNumber + 1;
    }
    }
    }
}
