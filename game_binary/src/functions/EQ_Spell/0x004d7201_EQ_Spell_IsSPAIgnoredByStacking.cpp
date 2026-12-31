
// 0x004d7201 EQ_Spell_IsSPAIgnoredByStacking
// MMOBUGS (EQClasses.cpp:4708, a static member), Mac (__ZN8EQ_Spell22IsSPAIgnoredByStackingEi) and PPC name it, right after
// EQ_Spell's destructor, as here; ours was the free isAttributeStackable. It returns 1 for the spell-effect ids stacking ignores.
// Caller: EQ_Character::FindAffectSlot 0x004c7a3e.
#include "EQ_Spell.h"
// It returns bool, as MMOBUGS declares it (ours returned char).
bool EQ_Spell::IsSPAIgnoredByStacking(int attributeId)   // 0x004d7201
{
    switch (attributeId) {
        case 13: case 24:
        case 35: case 36:
        case 57:
        case 65: case 66:
        case 79:
        case 116:
        case 124: case 125: case 126: case 127: case 128:
        case 129: case 130: case 131: case 132: case 133:
        case 134: case 135: case 136: case 137: case 138:
        case 139: case 140: case 141: case 142: case 143: case 144:
        case 148: case 149:
        case 254:
            return 1;
        default:
            return 0;
    }
}
