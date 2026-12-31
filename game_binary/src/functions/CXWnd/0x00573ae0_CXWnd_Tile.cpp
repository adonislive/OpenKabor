#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)

// 0x00573ae0 CXWnd_Tile, the C form of MMOBUGS's int CXWnd::Tile(bool) and Mac's Tile(bool): empty in this build, 0. OnTileBox 0x00573aa0
// calls it with 0 / 1, Show 0x00572310 and CXWndManager::OnWindowCloseBox 0x0059fc50 with 0 when they hide a window, each as a member call on the window.
// Left on purpose (measured): declared as a CXWnd member, the CTrackingWnd ctor 0x00437f45 compiles to 0x352 bytes, not 0x350.
int __stdcall CXWnd_Tile(bool tile)   // 0x00573ae0 (was ours, ReturnZeroForFlag)
{
    return 0;
}

#include "CTabWnd.h"
int CTabWnd::ReturnZeroForFlag(int)   // CTabWnd vtable 0x005eae00 slot 63 = 0x00573ae0, the same code (returns 0, one argument), folded (compiler_generated.txt fold line)
{
    return 0;
}
