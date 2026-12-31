
// 0x00440dc8 EQ_CharCreateS_IsClassNecromancerOrShadowKnight
// Our name; Mac and PPC name nothing here. The body tests CLASS_NECROMANCER (11) or
// CLASS_SHADOWKNIGHT (5); our earlier name, IsClassNecromancerOrEnchanter, said Enchanter (14). Caller: draw
// 0x00443e40 (three calls), beside IsEvilRace 0x00440da3.
// thiscall (ECX=this), 0 stack args, RET

#include "EQ_CharCreateS.h"
#include "EQ_Character.h"   // the constants this file now names
int EQ_CharCreateS::IsClassNecromancerOrShadowKnight()   // 0x00440dc8
{
    int result = 0;
    unsigned int classId = ClassIndex;
    classId++;
    if (classId == CLASS_NECROMANCER || classId == CLASS_SHADOWKNIGHT)
        result = 1;
    return result;
}
