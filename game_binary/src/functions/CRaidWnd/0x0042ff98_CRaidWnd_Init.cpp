#include "CRaidWnd.h"
#include "CRaid.h"
// 0x0042ff98 CRaidWnd_Init
// MMOBUGS's list's name only (EQClasses.h:3874, void Init(void), private; EQClasses.cpp:2495, between the constructor
// 0x0042fc89 and Activate 0x0042ffbc, as this address sits in ours); Mac and PPC have no such name. Ours: BBB. The same
// shape as CRaidOptionsWnd::Init 0x0042f88e: if the window has its SidlPiece, it refreshes the buttons (UpdateButtons 0x00431544),
// clears the player list (ClearPlayerList 0x004307eb) and has g_RaidInfo refill it (CRaid::UpdateRaidPlayerList
// 0x0049e395). Caller: Activate 0x0042ffbc, first thing.
void CRaidWnd::Init()   // 0x0042ff98
{
    if ((int)SidlPiece) {
        UpdateButtons(); // 0x00431544
        ClearPlayerList(); // 0x004307eb
        g_RaidInfo.UpdateRaidPlayerList(); // 0x0049e395
    }
}
