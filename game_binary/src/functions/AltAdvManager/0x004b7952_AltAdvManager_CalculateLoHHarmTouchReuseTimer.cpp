
// 0x004b7952 AltAdvManager_CalculateLoHHarmTouchReuseTimer
// MMOBUGS's list, Mac (__ZN13AltAdvManager31CalculateLoHHarmTouchReuseTimerEP5EQ_PCi) and PPC name it, the same signature; ours
// was AdjustSpellRecastTimeByClassAbility. It shortens the timer by the Paladin's AA 0xC8 or the Shadowknight's 0xC9: Lay on
// Hands and Harm Touch. Caller: msg_launchspell_info 0x004dd19d.
// id=0 as flag, nested ifs no goto

#pragma optimize("y", on)

#include "EQ_Character.h"

#include "AltAdvManager.h"
#include "EQ_PC.h"
int AltAdvManager::CalculateLoHHarmTouchReuseTimer(EQ_PC* charInfo, int baseRecastTime)   // 0x004b7952
{
    int id = 0;

    if (charInfo->Class == CLASS_PALADIN) {
        if (charInfo->GetAbility(0xc8)) id = 0xc8; // 0x004c3fb0
    }
    if (!id && charInfo->Class == CLASS_SHADOWKNIGHT) {
        if (charInfo->GetAbility(0xc9)) id = 0xc9; // 0x004c3fb0
    }
    if (id) {
        int r = charInfo->GetAbility(id); // 0x004c3fb0
        if (r) baseRecastTime += r * -0xafc80;
    }
    return baseRecastTime;
}
