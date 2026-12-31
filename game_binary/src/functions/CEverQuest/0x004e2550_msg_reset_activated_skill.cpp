#include "CDisplay.h"
#include "Packets.h"   // buffTimer, message 0x423D
#include "EQ_PC.h"
extern int g_0x007cd650[]; // ability timer array

// 0x004e2550 msg_reset_activated_skill
// PPC names it, msg_reset_activated_skill(SkillTmrMsg*); ours was UpdateAbilityTimer. Message 0x423D (ResetSkill): it sets a
// skill's reuse time.
// cdecl, 1 arg (struct pointer)
// Checks global 0x7f94e8 != 0, then computes index from short at [arg]
// index = (short)[arg+0], ticks = [arg+4] * 1000 + [global+0xC8]
// Stores to array at 0x7cd650[index]
// ============================================================


extern "C" void __cdecl msg_reset_activated_skill(buffTimer* arg)   // 0x004e2550; message 0x423D
{
    if (g_pCharInfo != 0) {
        CDisplay* display = g_pDisplay;
        int ticks = arg->duration * 1000 + display->GameTimeMs;
        short id = arg->abilityId;
        g_0x007cd650[id] = ticks;
    }
}
