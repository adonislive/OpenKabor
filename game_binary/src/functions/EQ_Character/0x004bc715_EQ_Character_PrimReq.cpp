// 0x004bc715 EQ_Character_PrimReq
// Mac (__ZN12EQ_Character7PrimReqEsh) and PPC (PrimReq__12EQ_CharacterFsUc) name it, with the same signature; ours was
// GetCharacterAttributeValue. It reads the table 0x00605448, 15 classes per attribute: a class's prime requirement.

extern "C" short g_0x00605448[];   // 0x00605448 the attribute table, shorts (EQ_Character_data.cpp)
#include "EQ_Character.h"
// 0x004bc715
short EQ_Character::PrimReq(short classId, unsigned char attrType)
{
    int idx = (int)attrType * 15 + (int)classId;
    return (unsigned char)g_0x00605448[idx];
}
