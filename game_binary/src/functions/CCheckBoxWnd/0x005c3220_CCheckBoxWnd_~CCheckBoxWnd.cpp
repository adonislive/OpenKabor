#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)

// 0x005c3220 CCheckBoxWnd::~CCheckBoxWnd (Mac, MMOBUGS EQClasses.h:1189): stores the vtable 0x005ebd24, then the CButtonWnd part
// (~CButtonWnd 0x00594a90)
#include "CCheckBoxWnd.h"   // on the header class (0x005c3220, 0x005ebd24)
// 0x005c3220
CCheckBoxWnd::~CCheckBoxWnd()   // the compiler stores the vtable (0x005ebd24) and calls ~CButtonWnd 0x00594a90
{
}
