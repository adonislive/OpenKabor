#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
#include "CXWndManager.h"   // CClickStickInfo (0x005c3590, 0x005ebe24)
// 0x005c3590 CClickStickInfo::~CClickStickInfo (MMOBUGS EQClasses.h:1207, Mac): the record's destructor; it only stores the vtable 0x005ebe24 (its deleting
// destructor, the vtable's one slot, is 0x005c3570)
CClickStickInfo::~CClickStickInfo()   // the compiler stores the vtable (0x005ebe24)
{
}
