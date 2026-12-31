#include "CContextMenu.h"   // (its CListWnd.h replaces the local declaration of CListWnd's dtor that stood here)


// ============================================================
// Destructors: vtable set + JMP to parent dtor (11 bytes each)
// Pattern: c7 01 XX XX XX XX e9 XX XX XX XX
// ============================================================

// 0x00417905 ~CContextMenu
CContextMenu::~CContextMenu()   // the compiler stores the vtable (0x005e4a24) and calls ~CListWnd 0x00578d50
{
}
