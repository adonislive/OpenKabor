#include "EQMisc.h"   // ViewActor
extern int g_0x0063d6c0; // best guess: ViewActor

// 0x004ac9f7 CDisplay_SetViewActor
#include "CDisplay.h"
#include "EQGfx_Dx8.h"   // t3dGetActorLocation
int __cdecl fdebug(const char* fmt, ...);   // definer's C++ declaration; 0x00564b10




#pragma optimize("y", off)
// 0x004ac9f7
void CDisplay::SetViewActor(int actorId) {
    int oldActor = ViewActor;   // 0x0063d6c0
    if (oldActor) {
        _imp__t3dSetActorInvisible(oldActor, 0);   // 0x007f9ac0
    }
    ViewActor = actorId;   // 0x0063d6c0
    if (actorId) {
        float pos[7];
        t3dGetActorLocation(actorId, pos);   // 0x007f99c8
        int result = _imp__t3dSetCameraLocation(World, Camera, pos);   // 0x007f9ae4
        if (result) {
            fdebug((const char*)("* Bad Initial Camera Location %f, %f, %f, error_code = %d (SetViewActor)\n"),(double)pos[0], (double)pos[1], (double)pos[2], result);   // 0x00564b10; 0x00604da8
        }
    }
    NearbyActorsTime = 0;
}
#pragma optimize("y", on)
