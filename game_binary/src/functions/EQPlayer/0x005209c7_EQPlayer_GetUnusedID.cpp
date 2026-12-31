extern unsigned short g_0x0060fcfc; // best guess: null_00000001h_0060fcfc

// 0x005209c7 EQPlayer_GetUnusedID (PPC, in this slot; MMOBUGS EQClasses.h:5731; our earlier name GenerateUniqueSpawnId)

#include "EQPlayer.h"

unsigned int EQPlayer::GetUnusedID()   // 0x005209c7
{
    int i = 0;
    if (g_NextUniqueSpawnId >= 5000 || g_NextUniqueSpawnId == 0)   // 0x0060fcfc
        g_NextUniqueSpawnId = 1;   // 0x0060fcfc
    do {
        if (IdUsed(g_NextUniqueSpawnId) == 0) // 0x0060fcfc; 0x0052099d
            goto done;
        g_NextUniqueSpawnId = (unsigned short)(g_NextUniqueSpawnId + 1);   // 0x0060fcfc
        if (g_NextUniqueSpawnId >= 5000 || g_NextUniqueSpawnId == 0)   // 0x0060fcfc
            g_NextUniqueSpawnId = 1;   // 0x0060fcfc
        i++;
    } while (i < 5000);
    g_NextUniqueSpawnId = 0;   // 0x0060fcfc
    *(char *)0 = 10;   // 0x00000000 (-- deliberate null store, no symbol)
done:
    {
        unsigned int result = *(unsigned int *)&g_NextUniqueSpawnId;   // 0x0060fcfc
        g_NextUniqueSpawnId++;   // 0x0060fcfc
        return result;
    }
}
