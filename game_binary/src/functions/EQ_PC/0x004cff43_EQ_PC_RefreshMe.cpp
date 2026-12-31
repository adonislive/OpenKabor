
// 0x004cff43 EQ_PC_RefreshMe
// MMOBUGS's list (EQClasses.cpp:4438, RefreshMe(int)) names it; Mac's and PPC's strings have no name for it. Ours was
// ResetPlayerStats. It sets HP and mana to their maximums (mana to 0 when the flag is 0), clears stun and fatigue, stands the
// player and ends a duel.
#include "EQ_PC.h"
#include "EQMisc.h"   // g_DuelTarget
// 0x004cff43
void EQ_PC::RefreshMe(int shouldResetMana) {
    CurHPWithoutItems = ((short)Max_HP(0));
    Mana = Max_Mana();
    StunnedState = 0; Fatigue = 0;
    StandingState = 0x64;
    if(!shouldResetMana) Mana = 0;
    g_InDuel = 0;
    g_DuelTarget = 0;
    g_DuelChallenger = 0;
}
