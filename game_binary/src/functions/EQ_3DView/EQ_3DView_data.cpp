// EQ_3DView_data.cpp -- EQ_3DView's data, each datum defined once under the exact name its callers spell.
// Placement at the address is a link step.
#pragma bss_seg(".datz$0063aea8")
int g_0x0063aea8;   // 0x0063aea8 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$0063aeac")
int g_0x0063aeac;   // 0x0063aeac zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$0063aea4")
char g_0x0063aea4;   // 0x0063aea4 zero-fill: placed by its section name
#pragma bss_seg()
// Stored .data: the initial value is the binary's bytes at the address.
__declspec(selectany) short g_0x005fea60 = 255;   // 0x005fea60 (ff 00); ?g_0x005fea60@@3FA; from 0x0043c1a7 DisplaySpells (stored air value (init 0xff))
// 0x00795a48, 0x00795a4c, 0x00797b64 (same caller) left undefined: inside the EQ_Image table 0x0079541c imageTable[3002]
// C-name strings that one caller declares as a char array and another with a different type; a C
// name carries no type, so each is defined as the char[] text the binary holds. Multi-class: most referencing objects, tie ->
// the class of the lowest-address referencing function.
extern "C" {
}
// Zero-filled names inside another name's range or a declared table: the callers compile identical only as
// separate variables (measured: one table + element macros changed EQ_DragItem::draw, 4344 -> 4379 B), so each is its own datum.
#pragma bss_seg(".datz$00795a48")
int g_0x00795a48;   // 0x00795a48 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$00795a4c")
int g_0x00795a4c;   // 0x00795a4c zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$00797b64")
int g_0x00797b64;   // 0x00797b64 zero-fill: placed by its section name
#pragma bss_seg()
// Strings the callers once spelled const but the binary keeps writable in .data: callers now spell
// extern char g[]; the datum runs to the next spelled address with the binary's bytes.
// Data placement (holefill.py): eqgame data no definition of ours covered, placed by name
extern "C" {  }   // 0x00797b68 zero-fill, 1176 B no definition of ours covered (after ?g_0x00797b64@@3HA)
#pragma bss_seg(".datz$00797b68")
extern "C" { unsigned char g_0x00797b68[1176]; }   // 0x00797b68 zero-fill: placed by its section name
#pragma bss_seg()
// Data placement (packfix.py): containers for data at addresses that are not multiples of 4
extern "C" {  }   // 0x00798548..0x0079854c
#pragma bss_seg(".datz$00798548")
extern "C" { unsigned char g_0x00798548[4]; }   // 0x00798548 zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x0079854c..0x00798550
#pragma bss_seg(".datz$0079854c")
extern "C" { unsigned char g_0x0079854c[4]; }   // 0x0079854c zero-fill: placed by its section name
#pragma bss_seg()
