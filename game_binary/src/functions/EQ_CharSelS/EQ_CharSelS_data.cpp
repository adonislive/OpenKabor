// EQ_CharSelS_data.cpp -- EQ_CharSelS's data, each datum defined once under the exact name its callers spell.
// Placement at the address is a link step.
// Its 7 zero-filled ints 0x0079546c-0x00795488 are left undefined: inside the EQ_Image table 0x0079541c.
// Names used by several classes: most referencing objects, tie -> lowest-address referencer.
#pragma bss_seg(".datz$007d01e0")
int g_0x007d01e0;   // 0x007d01e0 zero-fill: placed by its section name
#pragma bss_seg()
// Zero-filled names inside another name's range or a declared table: the callers compile identical only as
// separate variables (measured: one table + element macros changed EQ_DragItem::draw, 4344 -> 4379 B), so each is its own datum.
#pragma bss_seg(".datz$0079546c")
int g_0x0079546c;   // 0x0079546c zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$00795470")
int g_0x00795470;   // 0x00795470 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$00795474")
int g_0x00795474;   // 0x00795474 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$00795478")
int g_0x00795478;   // 0x00795478 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$00795480")
int g_0x00795480;   // 0x00795480 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$00795484")
int g_0x00795484;   // 0x00795484 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$00795488")
int g_0x00795488;   // 0x00795488 zero-fill: placed by its section name
#pragma bss_seg()
// Stored C-name buffers / strings used by address: a C name carries no type; the datum runs to the next
// spelled address with the binary's bytes.
// Strings the callers once spelled const but the binary keeps writable in .data: callers now spell
// extern char g[]; the datum runs to the next spelled address with the binary's bytes.
// Data placement (holefill.py): eqgame data no definition of ours covered, placed by name
extern "C" {  }   // 0x0079547c zero-fill, 4 B no definition of ours covered (after ?g_0x00795478@@3HA)
#pragma bss_seg(".datz$0079547c")
extern "C" { unsigned char g_0x0079547c[4]; }   // 0x0079547c zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x0079548c zero-fill, 8 B no definition of ours covered (after ?g_0x00795488@@3HA)
#pragma bss_seg(".datz$0079548c")
extern "C" { unsigned char g_0x0079548c[8]; }   // 0x0079548c zero-fill: placed by its section name
#pragma bss_seg()
