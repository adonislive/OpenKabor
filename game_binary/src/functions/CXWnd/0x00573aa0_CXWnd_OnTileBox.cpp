#include "CXWnd.h"
#include "CXWndManager.h"

extern "C" CXWndManager** g_ppCXWndManager;   // 0x00809c34; CXWnd::sm_pMgr: the address of the window manager pointer

// 0x00573aa0 CXWnd::OnTileBox (Zeal's vtable slot 39, MMOBUGS, Mac OnTileBox()): a tiled window untiles (Tile 0x00573ae0), is centred
// (Center 0x00574a80) and brought to the top (BringWndToTop 0x005a0b40); an untiled one tiles. 0 either way
#pragma optimize("t", on)
int __stdcall CXWnd_Tile(bool tile);   // the definer's declaration (?CXWnd_Tile@@YGH_N@Z, 0x00573ae0)
// 0x00573aa0
int CXWnd::OnTileBox() {   // CXWnd vtable 0x005eaa94 slot 39, int per the binary (0x00573aa0)
    union { int (__stdcall* f)(bool); int (CXWnd::*m)(bool); } u;   // 0x00573ae0: the definer's stdcall free function, called as a member of this window
    u.f = &::CXWnd_Tile;   // 0x00573ae0
    if (IsTiled) {
        (this->*u.m)(false);
        Center(); // 0x00574a80
        (*g_ppCXWndManager)->BringWndToTop(this, 1); // 0x00809c34; 0x005a0b40
        return 0;
    }
    (this->*u.m)(true);
    return 0;
}
#pragma optimize("s", on)
