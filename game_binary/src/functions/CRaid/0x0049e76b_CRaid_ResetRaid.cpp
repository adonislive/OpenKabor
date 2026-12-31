
// 0x0049e76b CRaid_ResetRaid

#include <string.h>  // memset (the real C runtime header)
#include "CRaid.h"
void CRaid::ResetRaid()   // 0x0049e76b
{
    memset(Members, 0, sizeof(Members));  // 0x005c6810
    memset(MemberPresent, 0, sizeof(MemberPresent));  // 0x005c6810
    memset(LeaderName, 0, sizeof(LeaderName));  // 0x005c6810
    memset(LooterNames, 0, sizeof(LooterNames));  // 0x005c6810
    TargetIndex = -1;
    MemberCount = 0;
    IsLeader = 0;
    Id = 0;
    State = 1;
    LootType = 1;
    TotalLevels = 0;
    UpdateOptionsWindow(); // 0x0049ea1c
    UpdateLevelAverage(); // 0x0049eaf5
}
