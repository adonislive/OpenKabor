// 0x004b1596 CDisplay::SetPlayerConstantAmbient

#include "CDisplay.h"
#include "EQPlayer.h"
#include "EQPMInfo.h"
struct T3D_RGB;

#include "EQGfx_Dx8.h"   // s3dGetNumSkinsAttachedToHierarchicalSprite, s3dGetSkinAttachedToHierarchicalSprite, s3dSetDMSpriteConstantAmbient, t3dGetDagSprite

struct Light {
    char pad_000[0x3b0];
    char flag;                       // +0x3b0
};





// 0x004b1596
void CDisplay::SetPlayerConstantAmbient(EQPlayer* entity, T3D_RGB* ambientValue)
{
    EQPlayer* e = entity;
    T3D_RGB* amb = ambientValue;
    EQPMInfo* actor = (EQPMInfo*)e->ActorInfo;
    if (actor == 0) return;
    int dag = (int)actor->ModelInfo;
    if (dag == 0) return;
    int numSkins = s3dGetNumSkinsAttachedToHierarchicalSprite(dag);   // 0x007f9844
    int i = 0;
    while (i < numSkins) {
        int skin = s3dGetSkinAttachedToHierarchicalSprite(i, dag);   // 0x007f9848
        s3dSetDMSpriteConstantAmbient(skin, amb);   // 0x007f9864
        i++;
    }
    Light* light = ((Light*)e->ActorInfo->Prototype);
    if (light == 0) return;
    if (light->flag != 1) return;
    if (e->GetArmorType(1) < 10) return; // 0x00520020
    if (e->GetArmorType(1) > 16) return; // 0x00520020
    int dagPtr = GetDagPointerByITS(e, 1, 1);
    if (dagPtr == 0) return;
    int sprite = t3dGetDagSprite(dagPtr);   // 0x007f99fc
    if (sprite == 0) return;
    int type = *(int*)sprite;
    int result = sprite;
    if (type != 0x14) {
        if (type != 0x48) return;
    } else {
        result = s3dGetSkinAttachedToHierarchicalSprite(0, sprite);   // 0x007f9848
    }
    if (result == 0) return;
    s3dSetDMSpriteConstantAmbient(result, amb);   // 0x007f9864
}
