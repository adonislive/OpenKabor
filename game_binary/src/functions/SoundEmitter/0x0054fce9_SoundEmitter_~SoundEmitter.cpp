// 0x0054fce9 SoundEmitter::~SoundEmitter
#include "MusicManager.h"
#include "SoundEmitter.h"
// 0x0054fce9
SoundEmitter::~SoundEmitter()   // 0x0054fce9 (vtable slot 0 through the scalar deleting dtor 0x0054fbd9)
{
    if (MusicId > 0) {
        MusicMgr->Stop(MusicId); // 0x00550b86
        MusicMgr->RemoveMusicTrackById(MusicId); // 0x00550aaf
    }
    SetAsset(0);   // 0x00550049
}
