// EQ_Item_data.cpp -- EQ_Item's data, each datum defined once under the exact name its callers spell.
// Placement at the address is a link step.
// Zero-filled buffers / tables / struct bases used by address: the decorated type, or an array running to
// the next named address (a C name: char[gap]); the size only places the datum, the binary stores no bytes here.
#pragma bss_seg(".datz$0063dc50")
char g_0x0063dc50;   // 0x0063dc50 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$0063dc90")
char g_0x0063dc90;   // 0x0063dc90 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$0063dd90")
char g_0x0063dd90;   // 0x0063dd90 zero-fill: placed by its section name
#pragma bss_seg()
// Data placement (holefill.py): eqgame data no definition of ours covered, placed by name
extern "C" {  }   // 0x0063dc54 zero-fill, 60 B no definition of ours covered (after ?g_0x0063dc50@@3DA)
#pragma bss_seg(".datz$0063dc54")
extern "C" { unsigned char g_0x0063dc54[60]; }   // 0x0063dc54 zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x0063dc94 zero-fill, 252 B no definition of ours covered (after ?g_0x0063dc90@@3DA)
#pragma bss_seg(".datz$0063dc94")
extern "C" { unsigned char g_0x0063dc94[252]; }   // 0x0063dc94 zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x0063dd94 zero-fill, 272 B no definition of ours covered (after ?g_0x0063dd90@@3DA)
#pragma bss_seg(".datz$0063dd94")
extern "C" { unsigned char g_0x0063dd94[252]; }   // 0x0063dd94 zero-fill: placed by its section name (split: the objects after it have their own symbols, below)
#pragma bss_seg()
#pragma bss_seg(".datz$0063de90")
extern "C" { unsigned char EQ_Note_c_tiEmpty[20]; }   // 0x0063de90 EQ_Note_c_tiEmpty: a copy of c_tiEmpty (the Mac build's name for the per-file empty CUITextureInfo); its chain follows EQ_Note's own functions zero-fill: placed by its section name; its own symbol, split from g_0x0063dd94
#pragma bss_seg()
