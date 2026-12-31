#include "SpellManager.h"
#include "EQ_Spell.h"
// 0x00550d79 SpellManager_~SpellManager


SpellManager::~SpellManager()
{
    for (int i = 0; i < 4000; i++) {
        EQ_Spell* spell = Spells[i];
        if (spell != DefaultSpell && spell) {
            spell->~EQ_Spell();
            ::operator delete(spell);  // 0x005c63b3
        }
    }
    EQ_Spell* def = DefaultSpell;
    if (def) {
        def->~EQ_Spell();
        ::operator delete(def);  // 0x005c63b3
    }
}
