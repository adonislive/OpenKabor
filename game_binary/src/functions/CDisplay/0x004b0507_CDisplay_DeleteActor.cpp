#include "EQMisc.h"   // ViewActor
extern int g_0x0063d6c0; // best guess: ViewActor
#include "EQGfx_Dx8.h"   // t3dDestroyActor
#include "CDisplay.h"
#include "EQPlayer.h"
#include "EQPMInfo.h"
// 0x004b0507 CDisplay_DeleteActor

// 0x004b0507
void CDisplay::DeleteActor(int actorToDelete) {
    if (WorldDisplayStarted && actorToDelete) {
        NearbyActorsTime = 0;
        if (ViewActor == actorToDelete) {   // 0x0063d6c0
            EQPlayer* self = g_pSelf;
            if (self == 0 || (int)self->ActorInfo == 0 ||
                (int)self->ActorInfo->ActorInstance == ViewActor) {   // 0x0063d6c0
                SetViewActor(0);
            } else {
                SetViewActor((int)self->ActorInfo->ActorInstance);
            }
        }
        t3dDestroyActor(World, actorToDelete);   // 0x007f994c
    }
}
