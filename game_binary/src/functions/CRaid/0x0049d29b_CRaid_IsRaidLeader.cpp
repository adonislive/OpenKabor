
// 0x0049d29b CRaid_IsRaidLeader
// Mac (__ZN5CRaid12IsRaidLeaderEv), PPC (IsRaidLeader__5CRaidFv) and MMOBUGS's list (EQClasses.cpp:3209) name it. Ours
// was IsRaidLeader1, since IsRaidLeader was our name for IsInvited 0x0049d26c. It returns IsLeader.
#include "CRaid.h"
bool CRaid::IsRaidLeader()   // 0x0049d29b
{ return IsLeader; }
