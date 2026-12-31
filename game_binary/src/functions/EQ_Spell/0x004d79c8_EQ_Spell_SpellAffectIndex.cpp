
// 0x004d79c8 EQ_Spell_SpellAffectIndex
// Our name stays under the hint rule: Mac (__ZNK8EQ_Spell12SpellAffectsEi), PPC and MMOBUGS (EQClasses.cpp:4711) call
// it SpellAffects, which reads as a yes/no test; it returns the slot (1-12) of the spell's effect equal to the id, or 0.
#include "EQ_Spell.h"
unsigned char EQ_Spell::SpellAffectIndex(int t) const   // 0x004d79c8 (a const method returning unsigned char, as Mac, PPC and MMOBUGS declare it)
{
    if(!this) return 0;
    for(int i=0;i<12;i++) { if((int)Attrib[i]==t) return (unsigned char)(i+1); } return 0; }
