// CXWndManager_data.cpp -- CXWndManager's data, each datum defined once under the exact name its callers spell.
// Placement at the address is a link step.
#pragma bss_seg(".datz$00809dc8")
int g_0x00809dc8;   // 0x00809dc8 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$00809dd0")
int g_FindWndLastPointX;   // 0x00809dd0 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$00809dd4")
int g_FindWndLastPointY;   // 0x00809dd4 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$00809fd4")
unsigned long g_0x00809fd4;   // 0x00809fd4 zero-fill: placed by its section name
#pragma bss_seg()
// Names whose callers declare them inside a multi-line list or block; a name used by several
// classes goes to the class with the most referencing objects, a tie to the class of the lowest-address referencer.
// Strings a caller declared as int / char, fixed in the caller: the caller now declares
// extern char g[], so its name is ?g@@3PADA; the bytes are the binary's, up to and including the NUL.
// Zero-filled names the earlier groups held back: C++ type from the decoration; a C name carries no type,
// so its largest declared builtin type is used, any pointer (also function pointers) as void*.
extern "C" {  }   // 0x00809dd8 .data zero-fill; _g_0x00809dd8; from 0x0059dcf0, 0x0059e6d0, 0x005a0530 (callers declare: CXWnd*; int)
#pragma bss_seg(".datz$00809dd8")
class CXWnd; extern "C" { CXWnd* g_0x00809dd8; }   // 0x00809dd8 zero-fill: placed by its section name
#pragma bss_seg()
// Zero-filled buffers / tables / struct bases used by address: the decorated type, or an array running to
// the next named address (a C name: char[gap]); the size only places the datum, the binary stores no bytes here.
// Left on purpose (measured, check 16): 0x00809de0 / 0x00809e30 / 0x00809e80 / 0x00809ed0 / 0x00809f20 / 0x00809f70 below are the six cursor CTextureAnimation objects (CXWnd 0x00573e80, CXWndManager 0x005a0690 and CDisplay 0x004a5866 declare them so).
// They are defined here as char[gap]: defined as CTextureAnimation, this object gains its own dynamic initializer (a .CRT$XCU entry calling ??0CTextureAnimation and registering ~CTextureAnimation with atexit), where eqgame constructs each in its own function (0x0059db00 / 0x0059db50 / 0x0059dba0 / 0x0059dbf0 / 0x0059dc40 / 0x0059dc90).
extern "C" {  }   // 0x00809de0 .data zero-fill, 80 bytes to the next named address; _g_0x00809de0; reached at 1 address(es); from 0x004a5866, 0x00573e80, 0x0059dc90, 0x005a0690
#pragma bss_seg(".datz$00809de0")
extern "C" { char g_CursorResizeNWSE[80]; }   // 0x00809de0 zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x00809e30 .data zero-fill, 80 bytes to the next named address; _g_0x00809e30; reached at 1 address(es); from 0x004a5866, 0x00573e80, 0x0059dc40, 0x005a0690
#pragma bss_seg(".datz$00809e30")
extern "C" { char g_CursorResizeNS[80]; }   // 0x00809e30 zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x00809e80 .data zero-fill, 80 bytes to the next named address; _g_0x00809e80; reached at 1 address(es); from 0x004a5866, 0x00573e80, 0x0059dbf0, 0x005a0690
#pragma bss_seg(".datz$00809e80")
extern "C" { char g_CursorResizeNESW[80]; }   // 0x00809e80 zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x00809ed0 .data zero-fill, 80 bytes to the next named address; _g_0x00809ed0; reached at 1 address(es); from 0x004a5866, 0x00573e80, 0x0059dba0, 0x005a0690
#pragma bss_seg(".datz$00809ed0")
extern "C" { char g_CursorResizeEW[80]; }   // 0x00809ed0 zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x00809f20 .data zero-fill, 76 bytes to the next named address; _g_0x00809f20; reached at 1 address(es); from 0x004a5866, 0x00573e80, 0x0059db50, 0x005a0690
#pragma bss_seg(".datz$00809f20")
extern "C" { char g_CursorDrag[76]; }   // 0x00809f20 zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x00809f70 .data zero-fill, 100 bytes to the next named address; _g_0x00809f70; reached at 1 address(es); from 0x004a5866, 0x00573e80, 0x0059db00, 0x005a0690
#pragma bss_seg(".datz$00809f70")
extern "C" { char g_DefaultCursor[80]; }   // 0x00809f70 zero-fill: placed by its section name (split: the objects after it have their own symbols, below)
#pragma bss_seg()
#pragma bss_seg(".datz$00809fc0")
extern "C" { char CParamFrame_c_tiEmpty2[20]; }   // 0x00809fc0 CParamFrame_c_tiEmpty2: a copy of c_tiEmpty (the Mac build's name for the per-file empty CUITextureInfo); the chain after CParamFrame's; a file with no code of its own between; named for CParamFrame zero-fill: placed by its section name; its own symbol, split from g_DefaultCursor
#pragma bss_seg()
// Data placement (holefill.py): eqgame data no definition of ours covered, placed by name
extern "C" {  }   // 0x00809dcc zero-fill, 4 B no definition of ours covered (after ?g_0x00809dc8@@3HA)
#pragma bss_seg(".datz$00809dcc")
extern "C" { unsigned char g_0x00809dcc[4]; }   // 0x00809dcc zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x00809ddc zero-fill, 4 B no definition of ours covered (after _g_0x00809dd8)
#pragma bss_seg(".datz$00809ddc")
extern "C" { unsigned char g_0x00809ddc[4]; }   // 0x00809ddc zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x00809fd8 zero-fill, 24 B no definition of ours covered (after ?g_0x00809fd4@@3KA)
#pragma bss_seg(".datz$00809fd8")
extern "C" { unsigned char CXWndManager_c_tiEmpty[24]; }   // 0x00809fd8 CXWndManager's copy of c_tiEmpty (the Mac build's name for the per-file empty CUITextureInfo, 234 copies there) zero-fill: placed by its section name
#pragma bss_seg()
