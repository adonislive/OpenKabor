#include "EQ_PC.h"

// 0x004f4f97 /played

void __cdecl display_played(char* characterName, unsigned int characterBirthdate, unsigned long totalPlaytimeMinutes);   // definer's C++ declaration; 0x004f4e19


class EQPlayer;   // Mac / PPC parameter type of do_played
// 0x004f4f97
void do_played(EQPlayer*, char*)
{
    EQ_PC* p = g_pCharInfo;
    display_played(p->Name, p->CreationTime, p->MinutesPlayed);   // 0x004f4e19
}
