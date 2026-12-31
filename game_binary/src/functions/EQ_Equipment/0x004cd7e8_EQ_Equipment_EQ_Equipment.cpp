
// 0x004cd7e8 EQ_Equipment_EQ_Equipment

extern "C" char* __cdecl strcpy(char*, const char*);


#include "EQ_Equipment.h"

EQ_Equipment::EQ_Equipment()   // 0x004cd7e8
{
    int zero = 0;

    strcpy(Name, "Fist");   // 0x00607488

    Damage = 2;
    MaxCharges = 0;
    EffectTypeEx = 0;
    Magic = 0;
    AttackDelay = 0x14;
    Range = 0;
    Skill = 0xd;
    Unknown108 = 0;
    Material = 0;
    Color = 0;
    Unknown0F7 = 0;
    ArmorClass = 0;
    Weight = 0;
    EquipableSlots = 0;
    Cost = 0;
    NoRent = 0;
    Light = 0;
    Unknown0D0 = 0.0f;
    Unknown0CC = 0.0f;
    Unknown0C8 = 0.0f;
    Unknown0C4 = 0.0f;
    EquipSlot = 0;
    ID = 0;

    // Strength, Intelligence and SellRate are written through these pointers on purpose (measured):
    // writing the three fields directly changes the code. Each points at one field and is never stepped.
    signed char* p_e4 = &Strength;
    signed char* p_e8 = &Intelligence;
    float* p_120 = &SellRate;
    strcpy(IDFile, "PLAYER_1");   // 0x006050ac

    IconID = 0;
    SpellIdEx = 0;
    *p_e4 = 0;
    SpellId |= (short)0xffff;

    Stamina = 0;
    Charisma = 0;
    Dexterity = 0;
    *p_e8 = 0;
    *p_120 = 1.0f;
    Agility = 0;
    Wisdom = 0;
    SaveMagic = 0;
    SaveFire = 0;
    SaveCold = 0;
    SaveDisease = 0;
    SavePoison = 0;
    Health = 0;
    EffectBuffType = 0;
    CastingLevel = 0;
    StackCount = 0;
    EffectType = 0;
    EffectDuration = 0;
    HouseLockID = 0;
    Unknown134 = 0;
    SkillModType = 0;
    SkillModValue = 0;
    BaneDmgRace = 0;
    BaneDmgBody = 0;
    BaneDmgAmount = 0;
    Unknown142 = 0;
    RecLevel = 0;
    RecSkill = 0;
    Unknown0146 = 0;
    ElemDmgType = 0;
    ElemDmgAmount = 0;

    int i = 0;
    int ln = 4;
    do {
        FactionModId[i] = 0;
        FactionModValue[i] = 0;
        i++;
    } while (--ln);

    Deity = 0;
    RequiredLevel = 0;
    BardType = 0;
    BardValue = 0;
    FocusSpellId = 0;
}
