// EQ_Equipment.h -- shared class header. The Type 0 item; `new 0x168`. No vtable.

#ifndef EQ_EQUIPMENT_H
#define EQ_EQUIPMENT_H

#include "EQ_Item.h"

class EQ_Equipment : public EQ_Item {   // 0x168 bytes, Type 0
public:
    signed char    Strength;            // +0x0E4  printed "STR"
    signed char    Stamina;             // +0x0E5  printed "STA"
    signed char    Charisma;            // +0x0E6  printed "CHA"
    signed char    Dexterity;           // +0x0E7  printed "DEX"
    signed char    Intelligence;        // +0x0E8  printed "INT"
    signed char    Agility;             // +0x0E9  printed "AGI"
    signed char    Wisdom;              // +0x0EA  printed "WIS"
    signed char    SaveMagic;           // +0x0EB  printed "SV MAGIC"
    signed char    SaveFire;            // +0x0EC  printed "SV FIRE"
    signed char    SaveCold;            // +0x0ED  printed "SV COLD"
    signed char    SaveDisease;         // +0x0EE  printed "SV DISEASE"
    signed char    SavePoison;          // +0x0EF  printed "SV POISON"
    short          Health;              // +0x0F0  printed "HP"
    short          Mana;                // +0x0F2  printed "MANA"
    short          ArmorClass;          // +0x0F4  printed "AC"
    signed char    MaxCharges;          // +0x0F6  charges per unit: quantity = (StackCount - 1) / MaxCharges + 1; a full stack is MaxCharges * 0x14
    unsigned char  Unknown0F7;          // +0x0F7  still unknown because only the ctor stores it (0) and nothing reads it. Zeal: GmFlag
    unsigned char  Light;               // +0x0F8  DoLight
    unsigned char  AttackDelay;         // +0x0F9  printed "Atk Delay"
    unsigned char  Damage;              // +0x0FA  printed "DMG"
    unsigned char  EffectTypeEx;        // +0x0FB  0 Combat, 1 3 5 cast time, 2 Worn, 3 EXPENDABLE, 4 Must Equip. Zeal's own comment says effect type
    unsigned char  Range;               // +0x0FC  printed "Range"; DoAttack
    unsigned char  Skill;               // +0x0FD  SkillUsed argument. 0xE 0xF food and drink, 0x14 scroll, 0x15 potion, 0x1B 0x1C ammo, 0x28 compass. MMOBUGS: ItemType; Zeal wins
    unsigned char  Magic;               // +0x0FE  bit 0 prints "MAGIC ITEM"; HitBySpell tests it
    unsigned char  CastingLevelEx;      // +0x0FF  caster level passed to CalcAffectChange; can_use_item compares it
    unsigned char  Material;            // +0x100  CDisplay::HandleMaterial
    unsigned char  Unknown0101[3];      // +0x101  no access; Zeal: top bytes of Material
    unsigned int   Color;               // +0x104  CDisplay::HandleMaterial
    short          Unknown108;          // +0x108  still unknown because only the ctor stores it (0) and nothing reads it. Zeal: Faction
    short          SpellIdEx;           // +0x10A  the scroll's spell: "Level Needed", "Mana Cost"; StartSpellScribe
    unsigned int   Classes;             // +0x10C  class bit mask, read as 32 bits: WAR .. BST
    unsigned int   Races;               // +0x110  race bit mask, read as 32 bits; +0x111 bits 0x10 0x20 are Iksar and Vah Shir
    // +0x114..+0x11D: one 10-byte buff record laid out like _GAMEBUFFINFO (EQ_Character.h), EffectBuffType .. HouseLockID below.
    // It is copied or passed whole from &EffectBuffType: SavePC, SavePCForce, DropHeldItemOnGround and EQ_Main::ProcessButton copy
    // its 10 bytes into the character's item-state arrays, a ground item or a packet; TotalItemSpellAffects 0x004c1235 and EQ_HSlider2::Activate 0x004986ac pass it on.
    unsigned char  EffectBuffType;      // +0x114  buff record BuffType; 0 none, >= 2 has an effect, 2 with EffectTypeEx 2 is worn
    unsigned char  CastingLevel;        // +0x115  buff record CasterLevel: CalculateSpellDuration argument
    unsigned char  StackCount;          // +0x116  buff record Modifier slot; stack size or charges left. Zeal union StackCount / Charges
    unsigned char  EffectType;          // +0x117  buff record Activated slot; DoAttack tests 0 for a combat proc
    short          SpellId;             // +0x118  buff record SpellId; printed as "Effect: %s"
    short          EffectDuration;      // +0x11A  buff record Ticks: CalculateSpellDuration result
    unsigned short HouseLockID;         // +0x11C  buff record Counters slot; HandleWorldMessage stores UpdatedItemValue; ClickedSwitch reads it
    unsigned char  Unknown011e[2];      // +0x11E  no access
    float          SellRate;            // +0x120  ValueBuy fld / fmul
    int            CastTime;            // +0x124  milliseconds for clickies; for food and drink it is the meal size ("This is a snack."). Every read is 32-bit, so Zeal's SkillMod arm has no reader
    unsigned char  Unknown0128[12];     // +0x128  no access
    int            Unknown134;          // +0x134  still unknown because only the ctor stores it (0) and nothing reads it. Zeal: RecastTime
    unsigned char  SkillModType;        // +0x138  printed "Skill Mod: %s"; read as a byte
    unsigned char  Unknown139;          // +0x139  no access
    short          SkillModValue;       // +0x13A  printed "+%d %%"
    short          BaneDmgRace;         // +0x13C  printed "Bane DMG" through GetRaceDesc
    short          BaneDmgBody;         // +0x13E  printed "Bane DMG" through GetBodyTypeDesc
    unsigned char  BaneDmgAmount;       // +0x140  printed "Bane DMG"
    unsigned char  Unknown0141;         // +0x141  no access
    unsigned short Unknown142;          // +0x142  still unknown because only the ctor stores it (0) and nothing reads it. Zeal: title
    unsigned char  RecLevel;            // +0x144  printed "Recommended level"; AntiTwinkAdj
    unsigned char  RecSkill;            // +0x145  printed "Recommended skill"; AntiTwinkAdj
    short          Unknown0146;         // +0x146  ctor only (one 16-bit store); still unknown because nothing reads it
    unsigned char  ElemDmgType;         // +0x148  1 Magic, 2 Fire, 3 Cold, 4 Poison, 5 Disease
    unsigned char  ElemDmgAmount;       // +0x149  printed "%s DMG: %d"
    short          FactionModId[4];     // +0x14A  EQ_ItemData::draw counts the pairs FactionModId[i] / FactionModValue[i] for "This item has a faction modifier."
    short          FactionModValue[4];  // +0x152  see FactionModId
    unsigned char  Unknown015A[2];      // +0x15A  still unknown because nothing in our code reads or writes it (the ctor's faction loop ends at +0x159)
    unsigned int   Deity;               // +0x15C  deity bit mask; can_use_item
    short          RequiredLevel;       // +0x160  printed "Required level"; can_use_item
    unsigned short BardType;            // +0x162  IsInstrument; GetItemClassDesc
    short          BardValue;           // +0x164  GetBardInstrumentMod 0x004c584e
    short          FocusSpellId;        // +0x166  printed "Focus Effect"; GetFocusItem

    EQ_Equipment();                // 0x004cd7e8  (474B)  — strcpy Name/IDFile + zero/default-init the item
    int IsWeapon();                // 0x004cd9c2  (37B)
    int IsScroll();                // 0x004cd9e7  (21B)
    int IsInstrument();            // 0x004cd9fc  (13B)
};

#endif // EQ_EQUIPMENT_H
