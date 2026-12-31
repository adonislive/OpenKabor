#include "EqSoundManager.h"

// 0x005493b5 _EverQuestinfo::SetAutoAttack
// Mac __ZN14_EverQuestinfo13SetAutoAttackEb, PPC SetAutoAttack__14_EverQuestinfoFb. The file name had __ (the class's own leading _
// after the address's); it now has one _ between every part.

#include "EQMisc.h"   // g_CombatMusic

void _EverQuestinfo::SetAutoAttack(bool on)   // 0x005493b5
{
    AutoAttack = on;
    if (g_pEqSoundManager) {
        int v = (on && g_CombatMusic) ? 1 : 0;
        g_pEqSoundManager->SetMusicSelection(2, v); // 0x004d54c1
    }
}
