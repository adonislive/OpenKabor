// 0x004c465a EQ_Character_GetBuff
// Zeal at this address (_GAMEBUFFINFO* GetBuff(WORD buff_slot), game_structures.h:1025-1026; Zeal's names outrank MMOBUGS's,
// ).Mac (__ZN12EQ_Character9GetEffectEs), PPC (GetEffect__12EQ_CharacterFs) and MMOBUGS's list
// (EQClasses.cpp:4213, GetEffect(int)) call it GetEffect. Ours was GetEffect_BuffSlot. It returns the buff in a slot.
#include "EQ_Character.h"
_GAMEBUFFINFO* EQ_Character::GetBuff(short buffSlot)   // the buff record: slots 0..14 in Buff, 15..29 in BuffsExt, else Buff[0]
{
    if (buffSlot >= 0 && buffSlot < 15) {
        return &Buff[buffSlot];
    }
    if (buffSlot >= 15 && buffSlot < 30) {
        return &BuffsExt[buffSlot - 15];
    }
    return &Buff[0];
}
