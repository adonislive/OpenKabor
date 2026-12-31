#include "EQPlayer.h"

// 0x0046a109 EQ_Overlay_drawExplicit
#include "EQGfx_Dx8.h"   // t3dOverlayApply
#include "EQ_Overlay.h"
#include "EQPMInfo.h"
void EQ_Overlay::drawExplicit(int drawMode, int destRect, int* srcRect) {   // 0x0046a109
    if(!IsActive()) return;
    EQPlayer* ent = g_pControlledPlayer;
    if(ent) {
        EQPMInfo* actor = ent->ActorInfo;
        if(actor && (char)(actor)->IsBlind) return;
    }
    t3dOverlayApply(drawMode, srcRect[0], srcRect[1], (int*)destRect);   // 0x007f9a7c
}
