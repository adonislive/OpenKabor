
// 0x00520a85 EQPlayer_Levitating (Mac, PPC, MMOBUGS EQClasses.h:5626; our earlier name IsPlayerInvulnerable): 1 when a
// player's character still has spell affect 0x39, levitation (TotalSpellAffects 0x004c6b6d)

#include "EQPlayer.h"
#include "EQ_Character.h"
int EQPlayer::Levitating()   // 0x00520a85
{
    if (Type == 0 && CharInfo && CharInfo->TotalSpellAffects(0x39, 1, 0) != 0) // 0x004c6b6d
        return 1;
    return 0;
}
