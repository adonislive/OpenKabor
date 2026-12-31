#include "CDisplay.h"
#include "EQ_Character.h"
#include "EQPlayer.h"
#include "EQPMInfo.h"
// 0x004c0102 EQ_Character_UnStunMe
// MMOBUGS's list (EQClasses.cpp:4120, right after StunMe 0x004c0001, as here), Mac (__ZN12EQ_Character8UnStunMeEv) and PPC name
// it; ours was SetGenericEnvironment_StunRelated (the callgraph's CDisplay_SetGenericEnvironment_StunRelated). It resets the
// display environment (CDisplay::SetGenericEnvironment 0x004aa8ea), clears StunEndTime and StunnedState and prints "You are no
// longer stunned". Callers: ApplyDamage 0x004c0150, DoPassageOfTime
// 0x004c131d, RemovePCAffectex 0x004cb0e2.

#include "StringTable.h"

#include "CEverQuest.h"

// 0x004c0102
void EQ_Character::UnStunMe() {   // 0x004c0102 (an EQ_Character member: this = the character)
    g_pDisplay->SetGenericEnvironment(); // 0x004aa8ea
    EQPlayer* spawn = SpawnInfo;
    EQPMInfo* actor = (spawn)->ActorInfo;
    actor->StunEndTime = 0;
    StunnedState = 0;
    g_pEverQuest->dsp_chat( // 0x00537f99
        g_pStringTable->getString(STR_YOU_ARE_NO_LONGER_STUNNED, 0), // 0x007f9490; 0x00550efe
        0x111, 1);
}
