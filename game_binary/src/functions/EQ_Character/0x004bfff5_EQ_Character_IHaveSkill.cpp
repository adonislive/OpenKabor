// 0x004bfff5 EQ_Character_IHaveSkill
// Zeal names it at the address (i_have_skill); MMOBUGS's list (EQClasses.cpp:4108), Mac (__ZN12EQ_Character10IHaveSkillEh) and
// PPC have IHaveSkill too. Ours was HasSkill2. It keeps int: unsigned char, as Mac, PPC and MMOBUGS declare it, grows its own
// code (it passes a to HasSkill 0x004b9f08) from 12 to 14 bytes, moving everything after it (tried, 0 of 4). It keeps
// returning short: MMOBUGS's int grows it to 15 bytes and shortens seven of its callers (tried, 0 of 4).
// Returns HasSkill's value: its callers use the result (the old stand-in declared void; 12 B either way).
#include "EQ_Character.h"
// 0x004bfff5
short EQ_Character::IHaveSkill(int a)
{
    return HasSkill(a);
}
