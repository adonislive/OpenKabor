
// 0x0049f884 CDisplay_SetHairOrBeard
#include <stdio.h>  // sprintf (the real C runtime header)
#include "EQ_Character.h"   // the constants this file now names
#include "CDisplay.h"
#include "EQPlayer.h"
#include "EQPMInfo.h"



#pragma optimize("y", off)
// 0x0049f884
int CDisplay::SetHairOrBeard(EQPlayer* entity, int attachmentId) {
    char path[128];
    EQPMInfo* actor = entity->ActorInfo;
    int dagPtr;
    if (attachmentId >= 2000)
        dagPtr = (int)actor->DagBeardPoint;
    else
        dagPtr = (int)actor->DagHairPoint;
    if (!dagPtr)
        return 0;
    attachmentId += GetRaceSexITOffset(entity);   // 0x0049f7c7 (the class's own member)
    if ((short)entity->Race == RACE_VAH_SHIR && (char)entity->Face != 7) {
        entity->HairStyle |= 0xff;
        entity->BeardStyle |= 0xff;
        attachmentId = 0;
    }
    sprintf(path, (const char*)((int)"IT%d"), attachmentId);  // 0x005c5f6c; 0x00603bd4
    int result = g_pDisplay->ChangeDag(dagPtr, path); // 0x004b088f
    return result != 0;
}
#pragma optimize("y", on)
