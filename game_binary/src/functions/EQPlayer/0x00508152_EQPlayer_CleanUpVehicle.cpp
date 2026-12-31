#include "EQPlayer.h"

// 0x00508152 EQPlayer_CleanUpVehicle (PPC CleanUpVehicle(), in this slot; MMOBUGS EQClasses.h:5672; our earlier name Dismount2, in no source; Dismount is 0x0051ff5f)
#include "EQPMInfo.h"
void EQPlayer::CleanUpVehicle()   // 0x00508152
{
    EQPlayer *current = g_pEntityList;   // the spawn list
    while (current) {
        if (current != this) {
            EQPlayer** attached = &current->ActorInfo->AttachedEntity;
            if (*attached == this)
                *attached = 0;
            if ((int)current->ActorInfo->Mount == (int)this)
                current->Dismount(); // 0x0051ff5f
            if ((int)current->ActorInfo->Rider == (int)this)
                Dismount(); // 0x0051ff5f
        }
        current = current->Next;
    }
}
