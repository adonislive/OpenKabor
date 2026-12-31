// SpellManager.h -- shared class header.
// No base (its EQ_Spell ctor call is on a `new 0x110` object, not on this -- EQ_Spell is not a base); `new 0x7d08`.
#ifndef SPELLMANAGER_H
#define SPELLMANAGER_H


class EQ_Spell;

class SpellManager {
public:
    SpellManager(char* filename);                                             // 0x00550bde (definer's signature)
    ~SpellManager();                                                          // 0x00550d79

    EQ_Spell* Spells[4000];                  // +0x0000  every lookup; a slot with no spell points at DefaultSpell (Zeal: Spells)
    int       Crcs[4000];                    // +0x3E80  ctor: crc32mem(spell, 0xCE); CastSpell reads it
    EQ_Spell* DefaultSpell;                  // +0x7D00  ctor: new EQ_Spell(0); the out-of-range result of every lookup
    int       DefaultCrc;                    // +0x7D04  ctor: crc32mem(DefaultSpell, 0xF0)
};                                                                // 0x7D08 bytes

// The spell manager: CEverQuest::DoLogin stores new SpellManager here. An alias, so the link name stays g_0x00805cb0; the global is declared once at the end of this header.
#define g_pSpellManager g_0x00805cb0   // 0x00805cb0

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" SpellManager* g_0x00805cb0;   // g_pSpellManager

#endif // SPELLMANAGER_H
