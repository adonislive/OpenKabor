// EQ_Bag_data.cpp -- EQ_Bag's data, each datum defined once under the exact name its callers spell.
// Placement at the address is a link step.
#pragma bss_seg(".datz$0063af30")
int g_0x0063af30;   // 0x0063af30 zero-fill: placed by its section name
#pragma bss_seg()
// 0x00795f68 (?g_0x00795f68@@3HA, from 0x0043e1b5 draw) left undefined: it is inside the EQ_Image table 0x0079541c imageTable[3002]
// Strings a caller declared as int / char, fixed in the caller: the caller now declares
// extern char g[], so its name is ?g@@3PADA; the bytes are the binary's, up to and including the NUL.
// Zero-filled names inside another name's range or a declared table: the callers compile identical only as
// separate variables (measured: one table + element macros changed EQ_DragItem::draw, 4344 -> 4379 B), so each is its own datum.
#pragma bss_seg(".datz$00795f68")
int g_0x00795f68;   // 0x00795f68 zero-fill: placed by its section name
#pragma bss_seg()
// Zero-filled names the earlier groups held back: C++ type from the decoration; a C name carries no type,
// so its largest declared builtin type is used, any pointer (also function pointers) as void*.
extern "C" {  }   // 0x00795f98 .data zero-fill; _g_0x00795f98; from 0x0043e1b5, 0x0044c2fe, 0x00454aa1 (callers declare: EQ_Image*; Img_ui*; int)
#pragma bss_seg(".datz$00795f98")
extern "C" { void* g_0x00795f98; }   // 0x00795f98 zero-fill: placed by its section name
#pragma bss_seg()
// Zero-filled buffers / tables / struct bases used by address: the decorated type, or an array running to
// the next named address (a C name: char[gap]); the size only places the datum, the binary stores no bytes here.
extern "C" {  }   // 0x0063aeb0 .data zero-fill, 4 bytes to the next named address; _g_0x0063aeb0; reached at 2 address(es); from 0x0043d728, 0x0043de05, 0x0043e04d
#pragma bss_seg(".datz$0063aeb0")
extern "C" { char g_0x0063aeb0[4]; }   // 0x0063aeb0 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$0063aeb4")
int g_0x0063aeb4;   // 0x0063aeb4 zero-fill: placed by its section name
#pragma bss_seg()
// Data placement (holefill.py): eqgame data no definition of ours covered, placed by name
extern "C" {  }   // 0x0063aeb8 zero-fill, 120 B no definition of ours covered (after ?g_0x0063aeb4@@3HA)
#pragma bss_seg(".datz$0063aeb8")
extern "C" { unsigned char g_0x0063aeb8[120]; }   // 0x0063aeb8 zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x00795f6c zero-fill, 44 B no definition of ours covered (after ?g_0x00795f68@@3HA)
#pragma bss_seg(".datz$00795f6c")
extern "C" { unsigned char g_0x00795f6c[44]; }   // 0x00795f6c zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x00795f9c zero-fill, 5056 B no definition of ours covered (after _g_0x00795f98)
#pragma bss_seg(".datz$00795f9c")
extern "C" { unsigned char g_0x00795f9c[5056]; }   // 0x00795f9c zero-fill: placed by its section name
#pragma bss_seg()
