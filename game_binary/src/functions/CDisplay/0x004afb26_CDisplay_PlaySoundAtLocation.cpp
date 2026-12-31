#include "EqSoundManager.h"
#include "CDisplay.h"

// 0x004afb26 CDisplay_PlaySoundAtLocation
#pragma pack(push, 1)
struct SoundCtrl_stub {
    char base[0x10];
    float x;
    float y;
    float z;
    float minDist;
    float maxDist;
    int pad24;
    int flags;
};
#pragma pack(pop)

struct SoundControl { public: SoundControl(); };   // definer's constructor (??0SoundControl@@QAE@XZ, 0x0054fb46)
// 0x004afb26
void CDisplay::PlaySoundAtLocation(float x, float y, float z, int soundId) {
    SoundCtrl_stub ctrl;
    ((SoundControl*)(&ctrl))->SoundControl::SoundControl(); // 0x0054fb46
    ctrl.x = x;
    ctrl.y = y;
    ctrl.z = z;
    ctrl.flags = 0;
    ctrl.minDist = 5.0f;
    ctrl.maxDist = 80.0f;
    g_pEqSoundManager->WavePlay(soundId, &ctrl); // 0x004d518b
}
