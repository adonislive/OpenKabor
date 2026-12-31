#include "EQ_PC.h"
// 0x004712bc EQ_Main_CalcDefense
#include "EQ_Main.h"
#include "EQ_Character.h"
int EQ_Main::CalcDefense()   // 0x004712bc
{
    EQ_Character* charInfo = g_pCharInfo;
    short ac = (charInfo->*(short (EQ_Character::*)(int))&EQ_Character::ac)(0);   // 0x004b9b8a (the definer is declared void; its result is the forwarded short)
    charInfo = g_pCharInfo;
    short def = charInfo->compute_defense(); // 0x004b9d19
    return ((int)def + (int)ac) * 1000 / 0x34F;
}
