#include "EqSoundManager.h"
#include "EQ_PC.h"

// 0x00548110 CEverQuest::loadSoundsGame
// Our eqgame names it: CEverQuest::DoMainLoop 0x0053df6e prints "DoMainLoop: call to loadSoundsGame." (0x00613460) just before
// calling it. PPC loadSoundsGame__10CEverQuestFv, in this function's slot; Mac has no such name. Ours was DoMainLoop_SetCurrentZone.
#include "CEverQuest.h"
#include "EQWorldData.h"
void CEverQuest::loadSoundsGame()   // 0x00548110
{
    char buf[32];
    g_pEQWorldData->GetZoneNameFromIndex(g_pCharInfo->ZoneId, buf); // 0x00523f73
    g_pEqSoundManager->SetCurrentZone(buf); // 0x004d5512
}
