#include "CXStr.h"

#include "CButtonWnd.h"   // on the header class (its base dtor call is ~CXWnd 0x005711e0)


#pragma optimize("t", on)

// 0x00594a90 CButtonWnd::~CButtonWnd (Mac, MMOBUGS ~CButtonWnd()): an empty body: the compiler stores the vtable and calls ~CXWnd 0x005711e0
// Source shape: compiled /Ot (the pragma), as eqgame's exception frame has it
CButtonWnd::~CButtonWnd()   // the compiler stores the vtable (0x005eaf00) and calls ~CXWnd 0x005711e0
{
}

#pragma optimize("s", on)
