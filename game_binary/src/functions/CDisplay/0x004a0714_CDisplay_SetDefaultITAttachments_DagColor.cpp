#include "CDisplay.h"
#include "EQ_Character.h"   // the constants this file now names
#include "EQPlayer.h"
#include "EQPMInfo.h"
#include "EQGfx_Dx8.h"   // _imp__t3dGetDagSprite
// 0x004a0714 CDisplay_SetDefaultITAttachments_DagColor
extern "C" int g_0x005fba28;


// 0x004a0714
void CDisplay::SetDefaultITAttachments_DagColor(EQPlayer* entity) {
    if ((short)entity->Race == RACE_VAH_SHIR) return;
    EQPMInfo* actor = entity->ActorInfo;
    if ((int)actor->DagHairPoint == 0) return;
    int headDag = (int)actor->DagHead;
    if (headDag == 0) return;
    int dagSprite = _imp__t3dGetDagSprite(headDag);  // 0x007f99fc
    if (dagSprite == 0 || *(int*)dagSprite == 0) {
        SetFHEB(entity, (char)entity->HairStyle, 2); // 0x0049f915
        (this->*(void (CDisplay::*)(int, char, int))&CDisplay::SetFHEB_Color)((int)entity, (char)entity->HairColor, 2);   // 0x004a0015 (definer: int (EQPlayer*, unsigned int, char))
    } else {
        ChangeDag((int)entity->ActorInfo->DagHairPoint, (char*)((int)&g_0x005fba28)); // 0x004b088f
    }
}
