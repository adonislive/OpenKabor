
// 0x0050bddc EQPlayer_DeleteMyMissiles (PPC, in this slot; MMOBUGS EQClasses.h:5673; our earlier name ClearMissileTargets,
// file label ~EQPlayer2_~EQMissile)
#include "EQPlayer.h"
#include "EQPMInfo.h"
#include "EQMissile.h"
void EQPlayer::DeleteMyMissiles()   // 0x0050bddc
{
    EQMissile* current = g_pMissileList;
    while (current) {
        EQMissile* next = current->Next;
        if ((short)current->TargetId == (short)SpawnId)   // this spawn is the missile's target: forget it
            current->TargetId = 0;
        if (current->ActorInfo) {
            EQPlayer** ptr = &current->ActorInfo->Following;
            if (*ptr == this)
                *ptr = 0;
        }
        if ((short)current->ShooterId == (short)SpawnId && current) {   // this spawn launched it: delete it
            current->~EQMissile();   // 0x00502dfa
            ::operator delete(current);  // 0x005c63b3
        }
        current = next;
    }
}
