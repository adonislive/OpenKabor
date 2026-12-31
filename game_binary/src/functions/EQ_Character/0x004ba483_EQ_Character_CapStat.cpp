#include "EQ_Character.h"
#include "EQPlayer.h"
#include "AltAdvManager.h"
// 0x004ba483 EQ_Character_CapStat
// MMOBUGS's list and PPC (CapStat__12EQ_CharacterFss) name it; ours was CalculateMaxStatAA2 (the callgraph's
// AltAdvManager_CalculateMaxStatAA2). It caps a stat value, raised by the stat AA for players.
// An EQ_Character member: this = the character (the stat functions
// call it on themselves; it reads Level and SpawnInfo). Was declared on a stand-in AltAdvManager that overlaid the character.
// VARIANT A -- breaks assumption: "the t<0 test must be `goto do_neg`" (an explicit label
// with 2 explicit preds). Instead neg is the natural FALL-OUT of an outer `if (t >= 0) {...}`
// region, and the `t>0xc` exit is the natural fall-out of the inner THEN-block.
// Predicted layout: dispatch, cap500(THEN), block06(ELSE), neg(fall-out), done.


short EQ_Character::CapStat(int statValue, int statType)   // 0x004ba483
{
    EQPlayer* aa;
    int t;
    int extra;

    aa = SpawnInfo;
    if (aa == 0 || (char)aa->Type != 0) goto done;
    t = (short)statType;
    if (t >= 0) {
        if (t > 6) {
            if (t <= 0xc) {
                if ((short)statValue > 0x1f4) statValue = 0x1f4;
                goto done;
            }
        } else {
            if (Level > 0x3c && aa->ActorInfo != 0) {
                extra = (Level - 9) * 5;
                extra += g_pAltAdvManager->CalculateMaxStatAA(this, t);
                if ((short)statValue > extra) statValue = extra;
            } else {
                if ((short)statValue > 0xff) statValue = 0xff;
            }
            if ((short)statValue < 1) statValue = 1;
            goto done;
        }
    }
    if ((short)statValue > 0xff) statValue = 0xff;
    if ((short)statValue < 1) statValue = 1;

done:
    return (short)statValue;
}
