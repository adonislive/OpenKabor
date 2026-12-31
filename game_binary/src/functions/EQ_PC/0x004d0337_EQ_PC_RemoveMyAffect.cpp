#include "EQ_Spell.h"
#include "StringTable.h"   // the constants this file now names
#include "SpellManager.h"
// 0x004d0337 EQ_PC_RemoveMyAffect  A1: true pointer-difference p - (base expr)

extern "C" bool IsValidSpellIndex(int);   // 0x004d79ea



#include "EQ_PC.h"
#include "EQMisc.h"   // token_string_to_client 0x004ef3bd
// 0x004d0337

char EQ_PC::RemoveMyAffect(short buffSlot)
{
    _GAMEBUFFINFO* buffData = 0;
    if (buffSlot >= 0) {
        unsigned char maxBuffs = ((unsigned char)GetMaxBuffs());   // 0x004c4637
        if (buffSlot < (short)(unsigned short)maxBuffs) {
            buffData = GetBuff(buffSlot);   // 0x004c465a
        }
    }
    if (SpawnInfo != 0 && buffData != 0) {
        if (IsValidSpellIndex((int)buffData->SpellId)) {   // 0x004d79ea
            int spellData = buffData->SpellId;
            EQ_Spell* spell;
            if (spellData >= 0 && spellData < 0xfa0) {
                spell = g_pSpellManager->Spells[spellData];
            } else {
                spell = g_pSpellManager->DefaultSpell;
            }
            if (spell != 0 && spell->SpellAffectIndex(0x65) == 0 && (char)spell->SpellType != 0) { // 0x004d79c8
                for (int i = 0; i < 12; i++) {
                    if (spell->Calc[i] == 0x6b || spell->Calc[i] == 0x6c || spell->Calc[i] == 0x78 || spell->Calc[i] == 0x7a)
                        goto cannot;
                }
                RemovePCAffect((int)(buffData));
                NotifyPCAffectChange(buffSlot, 1);
                return 1;
            }
        }
    cannot:
        token_string_to_client(this, (int)(STR_YOU_CANNOT_REMOVE_THIS_EFFECT), (int)(0xd), (short)(0));
    }
    return 0;
}
