#include "EQPlayer.h"
#include "CDisplay.h"
// 0x004aa9e2 CDisplay_UpdateMobileEmitterLocations
// MMOBUGS's list (EQClasses.cpp:3529, after SetupEmitterEnvironment 0x004aa957, as here) names it; Mac's and PPC's strings
// have no name for it. Ours was RealRender_World_EqMobileEmitter_Move. It moves every player's mobile sound emitter to the
// player's place.

#include "EqMobileEmitter.h"
#include "EQPMInfo.h"
// 0x004aa9e2
void CDisplay::UpdateMobileEmitterLocations() {
    EQPlayer* e = g_pEntityList;
    while (e) {
        EqMobileEmitter* emitter = e->ActorInfo->MobileEmitter;
        if (emitter) {
            emitter->Move(e->Y, e->X, e->Z); // 0x004d6766 (sound space: the game's Y, X, Z)
        }
        e = e->Next;
    }
}
