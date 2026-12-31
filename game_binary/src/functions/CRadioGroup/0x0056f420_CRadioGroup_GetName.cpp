
// 0x0056f420 CRadioGroup::GetName
// member function, ECX=this, 1 stack arg (the CXStr result's hidden pointer), RET 4
// Frame: PUSH EBP; MOV EBP,ESP; SUB ESP,8 (pragma t)
// MOV EAX,[ECX+4]; MOV [EBP-8],0; TEST EAX; JZ skip
// PUSH EBX; MOV [EBP-4],EAX; XOR EBX,EBX; MOV EAX,[EBP-4]
// LOCK INC [EAX]; SETZ BL; MOV [EBP-8],EBX; POP EBX
// MOV EAX,[EBP+8]; MOV ECX,[ECX+4]; MOV [EAX],ECX

#include "Interlocked.h"

#pragma optimize("t", on)
#pragma optimize("y", off)

#include "CRadioGroup.h"
// 0x0056f420
inline CXStr CRadioGroup::GetName() const   // 0x0056f420 (an inline member: a pick-any COMDAT, as eqgame keeps it apart from the identical ordinary /Ot 0x005814e0)
{
    return name;
}

// Link-steering item, NOT recovered source: with one function per file, no file holds the original TU's
// non-inlined use, so this unreferenced selectany pointer makes this object emit the inline member's pick-any copy; /OPT:REF drops it
__declspec(selectany) CXStr (CRadioGroup::*CRadioGroup_GetName_ref)() const = &CRadioGroup::GetName;
