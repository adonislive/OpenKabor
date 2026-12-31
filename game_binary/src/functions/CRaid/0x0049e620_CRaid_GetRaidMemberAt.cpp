// 0x0049e620 CRaid_GetRaidMemberAt
// Mac (__ZN5CRaid15GetRaidMemberAtEi), PPC (GetRaidMemberAt__5CRaidFi) and MMOBUGS's list (EQClasses.cpp:3299) name it.
// Ours was GetRaidMemberInfo. It returns the Members entry at an index, or 0 if the index is out of range or empty.
#include "CRaid.h"
RaidMember* CRaid::GetRaidMemberAt(int index)   // 0x0049e620
{
    if (index < 0 || index >= 0x48) return 0;
    if (MemberPresent[index] == 0) return 0;
    return &Members[index];
}
