#include "EQPlayer.h"
// 0x00520a3f EQPlayer_SetAndReserveID (Mac, PPC, MMOBUGS EQClasses.h:5706; our earlier name UpdateEntitySpawnId)

void EQPlayer::SetAndReserveID(unsigned short spawnID)   // 0x00520a3f
{
    if (spawnID > 0 && spawnID < 0x1388) {
        int idx = (int)spawnID;
        int *table = (int*)g_EntityArray;
        if (table[idx] == 0)
            table[idx] = (int)this;
    }
    SpawnId = spawnID;
}
