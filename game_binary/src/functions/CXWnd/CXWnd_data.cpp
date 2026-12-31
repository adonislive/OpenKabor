// CXWnd_data.cpp -- CXWnd's data, each datum defined once under the exact name its callers spell.
// Placement at the address is a link step.
#pragma bss_seg(".datz$00809988")
char g_0x00809988;   // 0x00809988 zero-fill: placed by its section name
#pragma bss_seg()
// Names used by several classes: most referencing objects, tie -> lowest-address referencer.
__declspec(selectany) unsigned char g_0x0062a864 = 255;   // 0x0062a864 .data stored (ff); ?g_0x0062a864@@3EA; from 0x00573fb0, 0x005a8f90, 0x005a91e0
// Zero-filled buffers / tables / struct bases used by address: the decorated type, or an array running to
// the next named address (a C name: char[gap]); the size only places the datum, the binary stores no bytes here.
extern "C" {  }   // 0x00809990 .data zero-fill, 676 bytes to the next named address; _g_0x00809990; reached at 1 address(es); from 0x004a5866, 0x00570870, 0x00570e20
// g_DefaultWindowDrawTemplate (CXWndDrawTemplate.h's alias): the CXWndDrawTemplate (0x2A4 = 676 bytes) every new window starts
// with; built by 0x00570870 -> 0x00570880, destroyed by 0x00570bf0 under the guard g_0x00809988, read as CXWndDrawTemplate by
// 0x00570e20 / 0x004a5866. Left on purpose (measured): defined here as its bytes -- a CXWndDrawTemplate definition adds
// the compiler's own construction (the inline ctor and its members' ctors) and an atexit destruction, which eqgame does in those
// functions.
#pragma bss_seg(".datz$00809990")
extern "C" { char g_0x00809990[676]; }   // 0x00809990 zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x00809c34 .data zero-fill, 36 bytes to the next named address; _g_0x00809c34; reached at 1 address(es); from 0x00413be9, 0x00414b55, 0x00417bf1, 0x00417f32 ...
#pragma bss_seg(".datz$00809c34")
extern "C" { char g_ppCXWndManager[4]; }   // 0x00809c34 zero-fill: placed by its section name -- CXWnd::sm_pMgr (its callers declare CXWndManager**); char[36], not that type: the 32 bytes after it are unnamed, and the size places the next datum (measured: as CXWndManager** g_ppCXWndManager the build is 0 of 4) (split: the objects after it have their own symbols, below)
#pragma bss_seg()
#pragma bss_seg(".datz$00809c38")
extern "C" { char CSidlScreenWnd_c_tiEmpty[32]; }   // 0x00809c38 CSidlScreenWnd_c_tiEmpty: a copy of c_tiEmpty (the Mac build's name for the per-file empty CUITextureInfo); its chain follows CSidlScreenWnd's own functions zero-fill: placed by its section name; its own symbol, split from g_ppCXWndManager
#pragma bss_seg()
// Data placement (holefill.py): eqgame data no definition of ours covered, placed by name
extern "C" { __declspec(selectany) char strings_DrawChildrenFailed[136] = "DrawChildren failed\n\0" "\0" "\0" "\0" "DrawCaret failed\n\0" "\0" "\0" "CXWnd::Draw failed\n\0" "DrawBackground failed\n\0" "\0" "DrawNC failed\n\0" "\0" "CUiTexturePiece::Tile failed\n\0" "\0"; }   // 0x0062a8c4 .data, 136 B no definition of ours covered (after _g_0x0062a8ac); typed (text)
extern "C" {  }   // 0x0080998c zero-fill, 4 B no definition of ours covered (after ?g_0x00809988@@3DA)
#pragma bss_seg(".datz$0080998c")
extern "C" { unsigned char g_0x0080998c[4]; }   // 0x0080998c zero-fill: placed by its section name
#pragma bss_seg()
