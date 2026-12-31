#include "EQ_PC.h"
extern int g_0x0060fcf8; // repopFlag

// 0x0052b067 CEverQuest::PrepareLocalPCForRepop
// Mac __ZN10CEverQuest22PrepareLocalPCForRepopEv, PPC PrepareLocalPCForRepop__10CEverQuestFv; the old label was
// CEverQuest_v::PrepareLocalPCForRepop, and the file name CEverQuest__PrepareLocalPCForRepop.
// ============================================================================
#include "CEverQuest.h"
void CEverQuest::PrepareLocalPCForRepop()   // 0x0052b067
{
    saveOptions();
    saveCustom();
    g_pCharInfo->PrepareForRepop((int*)(g_0x0060fcf8)); // 0x004cff9d
}
