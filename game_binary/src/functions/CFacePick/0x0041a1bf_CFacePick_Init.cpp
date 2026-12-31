#include "CFacePick.h"
#include "EQ_Character.h"   // the constants this file now names
#include "EQPlayer.h"
// 0x0041a1bf CFacePick_Init
// Mac (__ZN9CFacePick4InitEv), PPC (Init__9CFacePickFv) and MMOBUGS's list (EQClasses.h:1875); ours: SetDefaultFacialFeaturesByFace,
// not EQPlayer::SetDefaultFacialFeaturesByFace 0x005204ee, which keeps its name. It takes the player's race and face selections
// (SetFaceSelectionsFromPlayer 0x0041a84c), then shows or hides each feature row (ShowButtonGroup 0x0041a2c6) by the
// player's race and gender. Callers: the constructor 0x00419e8d, Activate 0x0041a316, OnProcessFrame 0x0041a484.

struct ActorInfoProto_0x0041a1bf {
    char pad[0x3b0];
    unsigned char GenderFlag;
};


#include "EQPMInfo.h"
void CFacePick::Init()   // 0x0041a1bf
{
    EQPlayer *self = g_pSelf;
    int FALSE_C = 0;
    if (self == 0 || self->ActorInfo == 0 || ((ActorInfoProto_0x0041a1bf*)self->ActorInfo->Prototype) == 0) {
        Race = 0;
        return;
    }
    Race = self->Race;
    SetFaceSelectionsFromPlayer(); // 0x0041a84c
    self = g_pSelf;
    int TRUE_C = 1;
    if ((((ActorInfoProto_0x0041a1bf*)self->ActorInfo->Prototype))->GenderFlag == TRUE_C) {
        ShowButtonGroup(3, TRUE_C);   // 0x0041a2c6
    } else {
        ShowButtonGroup(3, FALSE_C);   // 0x0041a2c6
    }
    char hasHair = g_pSelf->HasAttachedHair(); // 0x0052049a
    if (hasHair) {
        ShowButtonGroup(TRUE_C, TRUE_C);   // 0x0041a2c6
        ShowButtonGroup(2, TRUE_C);   // 0x0041a2c6
    } else {
        ShowButtonGroup(TRUE_C, FALSE_C);   // 0x0041a2c6
        ShowButtonGroup(2, FALSE_C);   // 0x0041a2c6
    }
    char hasBeard = g_pSelf->HasAttachedBeard(); // 0x00520436
    if (hasBeard) {
        ShowButtonGroup(4, TRUE_C);   // 0x0041a2c6
        ShowButtonGroup(5, TRUE_C);   // 0x0041a2c6
    } else {
        ShowButtonGroup(4, FALSE_C);   // 0x0041a2c6
        ShowButtonGroup(5, FALSE_C);   // 0x0041a2c6
    }
    self = g_pSelf;
    if (self->Race == RACE_BARBARIAN && (((ActorInfoProto_0x0041a1bf*)self->ActorInfo->Prototype))->GenderFlag == TRUE_C) {
        ShowButtonGroup(6, TRUE_C);   // 0x0041a2c6
    } else {
        ShowButtonGroup(6, FALSE_C);   // 0x0041a2c6
    }
}
