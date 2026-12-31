#include "EQPlayer.h"
// 0x0052099d EQPlayer_IdUsed (PPC, in this slot; MMOBUGS EQClasses.h:5727; our earlier name isSpawnIdValid): 1 when the
// id's slot in g_EntityArray holds a spawn
int EQPlayer::IdUsed(unsigned short spawnId)   // 0x0052099d
{
    EQPlayer* spawn;
    if (spawnId <= 0 || spawnId >= 0x1388) {
        spawn = 0;
    } else {
        spawn = g_EntityArray[spawnId];
    }
    return spawn != 0;
}
