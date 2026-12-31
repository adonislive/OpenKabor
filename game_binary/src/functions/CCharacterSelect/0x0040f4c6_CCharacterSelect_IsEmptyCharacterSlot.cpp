#include "CEverQuest.h"
#include "EQPlayer.h"

// 0x0040f4c6 CCharacterSelect_IsEmptyCharacterSlot
// MMOBUGS's list's name only (EQClasses.h:1084, int IsEmptyCharacterSlot(int)); ours: IsCharacterSlotEmpty, a free
// __stdcall IsCharacterSlotEmpty_impl that the callers reached through a union. eqgame calls it with this in ECX, and
// the body doesn't use it. 1 if the slot's name in g_pEverQuest->CharNames is "<none>". Callers: WndNotification
// 0x0040f278, NumberOfCharacters 0x0040f4ef, SelectCharacter 0x0040f56d, UpdateButtonNames 0x0040f9c0,
// CreateExplorationModePlayers 0x0040fc71 and RemoveExplorationModePlayers 0x0040fd65.
extern "C" int __cdecl strcmp(const char*, const char*);
#include "CCharacterSelect.h"
int CCharacterSelect::IsEmptyCharacterSlot(int charIndex)   // 0x0040f4c6
{
    return strcmp(g_pEverQuest->CharNames[charIndex], "<none>") == 0;   // 0x005fc560
}
