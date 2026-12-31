// 0x0050ba35 EQPlayer_IHaveFallen
#include "EQPlayer.h"
#include "EQ_Character.h"
void EQPlayer::IHaveFallen(float fallImpact)   // 0x0050ba35
{
    if (CharInfo) {
        short damage = CharInfo->TakeFallDamage(fallImpact); // 0x004bfe16
        short soundId = (damage >= 1) + 0x72;
        if (Type != 0)
            soundId = -1;
        if (soundId != -1)
            PlaySoundA((int)soundId); // 0x0050c23e
    }
}
