// HashMap_data.cpp -- HashMap's data, each datum defined once under the exact name its callers spell.
// Placement at the address is a link step.
// Names used by several classes: the class with the most referencing objects gets the datum; a tie
// goes to the class of the lowest-address referencing function.
#pragma bss_seg(".datz$00809968")
int g_0x00809968;   // 0x00809968 zero-fill: placed by its section name
#pragma bss_seg()
// link duplicates, data: each name below was defined by several function files (their extern "C" definitions); the one definition is here; the callers' lines become extern declarations.
extern "C" {  }   // 0x00809960 .data zero-fill, 4 bytes to the next named address; _g_0x00809960; reached at 1 address(es); referenced by 10 objects, defined by 3 of them (a link duplicate: 0x00566100, 0x005668d0, 0x00566970)
#pragma bss_seg(".datz$00809960")
extern "C" { char g_0x00809960[4]; }   // 0x00809960 zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x0080996c .data zero-fill, 28 bytes to the next named address; _g_0x0080996c; reached at 1 address(es); referenced by 10 objects, defined by 3 of them (a link duplicate: 0x00567420, 0x00567620, 0x00567b40)
#pragma bss_seg(".datz$0080996c")
extern "C" { char g_0x0080996c[4]; }   // 0x0080996c zero-fill: placed by its section name (split: the objects after it have their own symbols, below)
#pragma bss_seg()
#pragma bss_seg(".datz$00809970")
extern "C" { char CSidlScreenWnd_c_tiEmpty2[24]; }   // 0x00809970 CSidlScreenWnd_c_tiEmpty2: a copy of c_tiEmpty (the Mac build's name for the per-file empty CUITextureInfo); a file of its own just before CSidlScreenWnd's code: zlib and tree helpers sit between it and the previous chain, which is in another part of the binary; named for CSidlScreenWnd, the class after it zero-fill: placed by its section name; its own symbol, split from g_0x0080996c
#pragma bss_seg()
