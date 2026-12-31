
// 0x0049d26c CRaid_IsInvited
// Mac (__ZN5CRaid9IsInvitedEv), PPC (IsInvited__5CRaidFv) and MMOBUGS's list (EQClasses.cpp:3203) name it. Ours was
// IsRaidLeader, but it tests State's invited bit (2, CRaid.h:36), not leadership; the leader test is 0x0049d29b.
#include "CRaid.h"
bool CRaid::IsInvited()   // 0x0049d26c
{
    int tmp = State;
    return (char)((unsigned char)tmp >> 1) & 1;
}
