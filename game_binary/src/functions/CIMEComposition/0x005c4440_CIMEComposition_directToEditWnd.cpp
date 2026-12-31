#include "CIMEComposition.h"
#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)

// 0x005c4440 CIMEComposition::directToEditWnd(CEditWnd*) (MMOBUGS EQClasses.h:2339, Mac; our earlier stand-in:
// IMEContext_bns::setTargetWindow(int)): makes a non-null window the edit window the IME text goes to (EditWnd)
void CIMEComposition::directToEditWnd(CEditWnd* wnd) { if (wnd) { EditWnd = wnd; } }   // 0x005c4440
