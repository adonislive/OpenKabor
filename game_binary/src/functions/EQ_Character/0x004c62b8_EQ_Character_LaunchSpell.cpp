// 0x004c62b8 EQ_Character_LaunchSpell
// MMOBUGS's list (EQClasses.cpp:4243), Mac (__ZN12EQ_Character11LaunchSpellEhsPP7EQ_Item) and PPC name it
// EQ_Character::LaunchSpell(unsigned char, short, EQ_Item**). Here it is a free stand-in that returns 1, which DoPassageOfTime
// 0x004c131d and CastSpell 0x004c483b call as an EQ_Character member through a union. The file had no label line and was
// named after the class only.
char __stdcall EQ_Character_LaunchSpell(int, int, int)   // 0x004c62b8
{
    return 1;
}
