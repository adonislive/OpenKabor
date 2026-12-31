// 0x004d9126 CDisplay_GetAlternateAnimVariation
// PPC (GetAlternateAnimVariation__8CDisplayFiP8EQPlayerUc) names it; Mac's strings have no name for it. Ours was
// toggleAnimationState (the file name had no class). It picks the track variation to use for an animation from the variant
// tracks the player's prototype has (0 when it has none); GetAlternateTrackNumber 0x004d9192 calls it first.
#include "CDisplay.h"
#include "EQPlayer.h"
#include "EQPMInfo.h"

char CDisplay::GetAlternateAnimVariation(int animIndex, EQPlayer* entity, unsigned char currentState)   // 0x004d9126
{
    char* proto = (char*)entity->ActorInfo->Prototype;

    if (*(char*)(proto + 0x3b0) == 1) {
        int* entry = *(int**)(proto + 0x30 + animIndex * 4);
        if (entry) {
            char toggle;
            if (!currentState) {
                toggle = 1;
            } else {
                toggle = currentState != 1;
            }

            unsigned char idx = *(unsigned char*)((char*)entry + 0x1220);
            if (entry[(unsigned char)toggle * 0x91 + idx] != 0)
                return toggle;

            if (!currentState)
                goto done;

            if (!toggle)
                goto done;

            if (entry[idx] != 0)
                return 0;

            goto done;
        }
    }
    currentState = 0;
done:
    return currentState;
}
