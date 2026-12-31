
// 0x0049cf43 CRaid_CRaid
// Mac (__ZN5CRaidC1Ev), PPC (__ct__5CRaidFv) and MMOBUGS's list (EQClasses.cpp:3191) name it as our code does; it starts
// CRaid's run, right after ChannelServerApi's last function.

#include <string.h>  // memset (the real C runtime header)
#include "CRaid.h"
CRaid::CRaid() {
    Id = 0;
    memset(Members, 0, sizeof(Members));  // 0x005c6810
    memset(MemberPresent, 0, sizeof(MemberPresent));  // 0x005c6810
    memset(LeaderName, 0, sizeof(LeaderName));  // 0x005c6810
    MemberCount = 0;
    InviterHasNoRaid = 0;
    State = 1;
    memset(InviterName, 0, sizeof(InviterName));  // 0x005c6810
    TargetIndex = -1;
    IsLeader = 0;
    LootType = 1;
    memset(LooterNames, 0, sizeof(LooterNames));  // 0x005c6810
    TotalLevels = 0;
}
