// 0x00520929 EQPlayer_CanBeBald (Mac, PPC, MMOBUGS EQClasses.h:5616; our earlier name isFemaleTrollOrOgre_or_BeardRelated)
#include "EQPlayer.h"
#include "EQ_Character.h"   // the constants this file now names
int EQPlayer::CanBeBald()   // 0x00520929
{
    if (Gender != GENDER_MALE && Race != RACE_OGRE && Race != RACE_TROLL) return 0;
    return 1;
}
