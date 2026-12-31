
// 0x0049e1cf CRaid_GetLootType
// Mac (__ZN5CRaid11GetLootTypeEv), PPC (GetLootType__5CRaidFv) and MMOBUGS's list (EQClasses.cpp:3275) name it. Ours was
// GetRaidLootType. It returns LootType.
#include "CRaid.h"
int CRaid::GetLootType()   // 0x0049e1cf
{ return LootType; }
