
// 0x0049e619 CRaid_GetNumRaidMembers
// Mac (__ZN5CRaid17GetNumRaidMembersEv), PPC (GetNumRaidMembers__5CRaidFv) and MMOBUGS's list (EQClasses.cpp:3296) name
// it. Ours was GetRaidMemberCount. It returns MemberCount.
#include "CRaid.h"
int CRaid::GetNumRaidMembers()   // 0x0049e619
{ return MemberCount; }
