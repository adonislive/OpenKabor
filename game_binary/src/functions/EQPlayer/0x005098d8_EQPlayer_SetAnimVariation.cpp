// 0x005098d8 EQPlayer_SetAnimVariation
#include "EQPlayer.h"
#include "EQPMInfo.h"
void EQPlayer::SetAnimVariation()   // 0x005098d8
{
    EQPMInfo* actor = ActorInfo;
    AnimVariation &= 0;

    int *dagNodePtr = (int *)&actor->Prototype;
    char *dagNode = (char *)*dagNodePtr;
    if (!dagNode)
        return;
    if (*(unsigned char *)(dagNode + 0x3b0) != 1)
        return;

    int secondary = actor->SecondaryItemType;
    if (secondary) {
        if (actor->PrimaryItemType != 0) {
            AnimVariation = 3;
            return;
        }
        if (secondary == 4) {
            AnimVariation = 7;
            return;
        }
        AnimVariation = (secondary == 3) ? 2 : 5;
        return;
    }

    switch (actor->PrimaryItemType) {
    case 0:
        return;
    case 1:
        AnimVariation = 4;
        return;
    default:
        AnimVariation = 1;
        return;
    }
}
