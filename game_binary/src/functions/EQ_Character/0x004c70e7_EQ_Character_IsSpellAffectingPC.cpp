// 0x004c70e7 EQ_Character_IsSpellAffectingPC
// Zeal at this address (is_spell_affecting_pc(short spell_id), game_structures.h:1007-1008), MMOBUGS's list
// (EQClasses.cpp:4258), Mac (__ZN12EQ_Character18IsSpellAffectingPCEs) and PPC (IsSpellAffectingPC__12EQ_CharacterFs) name it;
// ours was HasSpellEffect.
// Key: for loop (not do-while) with signed short cast, goto for return buff[1]

#include "EQ_Character.h"
// 0x004c70e7

char EQ_Character::IsSpellAffectingPC(short spellId) {
    _GAMEBUFFINFO *buff;
    int i;
    for (i = 0; (short)i < (short)((unsigned char)GetMaxBuffs()); i++) {   // 0x004c4637
        buff = GetBuff((short)i);   // 0x004c465a
        if (buff->BuffType != 0 && buff->SpellId == spellId)
            goto found;
    }
    return 0;
found:
    return (char)buff->CasterLevel;
}
