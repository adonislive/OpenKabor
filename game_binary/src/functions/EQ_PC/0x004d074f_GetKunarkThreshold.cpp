// 0x004d074f GetKunarkThreshold
// Mac (__Z18GetKunarkThresholdP5EQ_PCsPi) and PPC (GetKunarkThreshold__FP5EQ_PCsPi) name it as our code does, a free function
// with the same arguments; the file name gave it a class it doesn't have (EQ_PC_GetKunarkThreshold), and it had no label line.
// the diff subtraction defined BEFORE adj's,
// so `sub ecx,0x32` (adj) is the last flag-setter before the clamp and c2 cannot fuse the
// sign test into `sub esi,eax` -- should force the explicit `test esi,esi ; jge`.
#include "SkillManager.h"
#include "EQ_PC.h"

extern "C" int __cdecl GetKunarkThreshold(EQ_PC* player, short skillId, int *skillLimitPtr)   // 0x004d074f
{
    if (!player)
        return 0;

    unsigned char level = player->Level;
    if (level < 0x33 || player->Expansions == 0) {
        int limit = SkillDict[skillId]->SkillCapsPre50[player->Class];
        if (*skillLimitPtr > limit) {
            *skillLimitPtr = limit;
            return 1;
        }
    } else {
        int kunarkCap = SkillDict[skillId]->SkillCapsPost50[player->Class];
        int threshold = SkillDict[skillId]->SkillCapsPre50[player->Class];
        int incFactor = 0;
        int diff = kunarkCap - threshold;
        int adj = (int)level - 0x32;
        if (diff < 0)
            diff = 0;
        incFactor = diff / 10;
        if (diff % 10 != 0)
            incFactor++;
        if (incFactor < 2)
            incFactor = 2;
        adj = adj * incFactor + threshold;
        if (adj > kunarkCap)
            adj = kunarkCap;
        if (*skillLimitPtr <= adj)
            return 0;
        *skillLimitPtr = adj;
        return 1;
    }
    return 0;
}
