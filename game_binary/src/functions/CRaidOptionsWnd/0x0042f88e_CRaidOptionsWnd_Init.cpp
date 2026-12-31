#include "CRaidOptionsWnd.h"
#include "CRaid.h"

// 0x0042f88e CRaidOptionsWnd_Init
// MMOBUGS's list's name only (EQClasses.h:3839, void Init(void), private; EQClasses.cpp:2474, between the constructor
// 0x0042f6db and Activate 0x0042f8b2, as this address sits in ours); Mac and PPC have no such name. Ours:
// InitializeRaidOptionsWindow. If the window has its SidlPiece, it refreshes the controls (UpdateComponents 0x0042f99d), clears the
// looter list (ClearLooterList 0x0042f943) and has g_RaidInfo refill it (CRaid::UpdateOptionsWindow 0x0049ea1c).
// Caller: Activate 0x0042f8b2, first thing.

void CRaidOptionsWnd::Init()   // 0x0042f88e
{
    if ((int)SidlPiece) {
        UpdateComponents(); // 0x0042f99d
        ClearLooterList(); // 0x0042f943
        g_RaidInfo.UpdateOptionsWindow(); // 0x0049ea1c
    }
}
