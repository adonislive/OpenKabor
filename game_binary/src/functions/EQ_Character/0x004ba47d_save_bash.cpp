// 0x004ba47d save_bash
// MMOBUGS's list names it EQ_Character::save_bash(int) (EQClasses.cpp:3919, between ElementResistDmg 0x004ba3cf and CapStat 0x004ba483, as here); ours
// was EQ_Character_GetStunChance. It returns 55. Kept a free stdcall function: its one caller, EQ_Character::ApplyDamage
// 0x004c0150, calls it through a union with this in ECX.
int __stdcall save_bash(int)   // 0x004ba47d
{
    return 55;
}
