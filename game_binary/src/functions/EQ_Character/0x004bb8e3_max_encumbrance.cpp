// 0x004bb8e3 max_encumbrance
// MMOBUGS's list (EQClasses.cpp:3982, after ApplyFatigue 0x004bb87b, as here), Mac (__ZN12EQ_Character15max_encumbranceEv) and PPC name it
// max_encumbrance(); ours was StrThunk. The weight a character can carry is its Str: it jumps to Str 0x004bafcb with the
// caller's ECX. Kept a free function: every caller (encum_factor 0x004bb9c7, EQ_Main::draw 0x00454aa1, GetLabelFromEQ
// 0x00436680) calls it through a union with ECX set.
// Tail call JMP to Str (0x004bafcb)
#include "EQ_PC.h"   // the real class
void max_encumbrance() {   // 0x004bb8e3
    union { int (EQ_Character::*m)(); void (__cdecl* f)(); } u;   // 0x004bafcb: the member, called with this function's ECX as before
    u.m = &EQ_Character::Str;
    u.f();
}
