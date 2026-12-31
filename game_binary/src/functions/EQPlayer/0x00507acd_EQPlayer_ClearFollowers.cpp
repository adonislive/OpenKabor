#include "EQPlayer.h"

// 0x00507acd EQPlayer_ClearFollowers
#include "EQPMInfo.h"
void EQPlayer::ClearFollowers()   // 0x00507acd
{
    EQPlayer *current = g_pEntityList;   // the spawn list
    while (current) {
        if (current != this) {
            EQPlayer** ptr = &current->ActorInfo->Following;
            if (*ptr == this) {
                *ptr = 0;
                if ((int)current == (int)g_pSelf)
                    current->TurnOffAutoFollow(); // 0x00507e0a
            }
        }
        current = current->Next;
    }
}
