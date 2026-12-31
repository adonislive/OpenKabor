// 0x004c6290 IsSpellEffectValid
// Our code's name, a free function (?IsSpellEffectValid@@YAHPAVEQ_Spell@@H@Z); the file name and the label gave it a class it
// doesn't have (EQ_Character_IsSpellEffectValid).
#include "EQ_Spell.h"
int __cdecl IsSpellEffectValid(EQ_Spell* spell, int effectIndex)
{
    unsigned char effectType = spell->Attrib[effectIndex];
    if (effectType == 0xfe)
        return 0;
    if (effectType == 0x0a && spell->Base[effectIndex] == 0)
        return 0;
    return 1;
}
