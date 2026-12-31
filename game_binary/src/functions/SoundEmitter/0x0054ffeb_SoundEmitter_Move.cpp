// 0x0054ffeb SoundEmitter::Move
#include "SoundEmitter.h"
#include "AudioObject.h"
void SoundEmitter::Move(float nx, float ny, float nz)   // 0x0054ffeb
{
    if (X == nx && Y == ny && Z == nz)
        return;
    X = nx;
    Y = ny;
    Z = nz;
    if (LoopingInstance) {
        LoopingInstance->Move(nx, ny, nz);   // AudioObject vtable slot 7
    }
}
