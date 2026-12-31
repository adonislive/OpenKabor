// CItemDisplayWnd_data.cpp -- CItemDisplayWnd's data, each datum defined once under the exact name its callers spell.
// Placement at the address is a link step.
// Stored .data: the initial value is the binary's bytes at the address.
__declspec(selectany) int g_0x005fd3ec = 3132;   // 0x005fd3ec .data stored (3c 0c 00 00); ?g_0x005fd3ec@@3HA; from 0x00425130 GetSizeString (best guess: null_00000C3Ch_005fd3ec)
// Short strings whose callers declare them int: the whole string + NUL lies inside the 4 bytes, so an
// int with the binary's 4 bytes owns all of it (the comment shows the text).
__declspec(selectany) int g_0x005fd47c = 6564645;   // 0x005fd47c; the bytes are the string "%+d"; from 0x004256b7; SF
// Strings a caller declared as int / char, fixed in the caller: the caller now declares
// extern char g[], so its name is ?g@@3PADA; the bytes are the binary's, up to and including the NUL.
// Zero-filled names inside another name's range or a declared table: the callers compile identical only as
// separate variables (measured: one table + element macros changed EQ_DragItem::draw, 4344 -> 4379 B), so each is its own datum.
#pragma bss_seg(".datz$00799764")
int g_0x00799764;   // 0x00799764 zero-fill: placed by its section name
#pragma bss_seg()
// Stored arrays the callers already spell as arrays: each runs to the next named address with
// the binary's bytes.
__declspec(selectany) int g_0x005fd3dc[4] = {0xc38,0xc39,0xc3a,0xc3b};   // 0x005fd3dc .data, 16 bytes to the next named address; ?g_0x005fd3dc@@3PAHA; from 0x00425130
// .rdata tables / GUID blocks: callers now spell extern const T g[]; each runs to the next named
// address with the binary's bytes.
__declspec(selectany) extern const int g_0x005e59e8[22] = {0x0,0x1,0x2,0x3,0x4,0x5,0x6,0x7,0x8,0x9,0xa,0xb,0xc,0xd,0xe,0xf,0x10,0x11,0x12,0x13,0x14,0x15};   // 0x005e59e8 .rdata, 88 bytes to the next named address; ?g_0x005e59e8@@3QBHB; from 0x00423640
__declspec(selectany) extern const int g_0x005e5a40[22] = {0x22e,0x22f,0x230,0x231,0x22f,0x232,0x233,0x234,0x235,0x236,0x236,0x237,0x238,0x239,0x23a,0x23b,0x23b,0x23c,0x23d,0x23e,0x23f,0x240};   // 0x005e5a40 .rdata, 88 bytes to the next named address; ?g_0x005e5a40@@3QBHB; from 0x00423640
// link duplicates, data: each name below was defined by several function files (their extern "C" definitions); the one definition is here; the callers' lines become extern declarations.
extern "C" {  }   // 0x008060d4 .data zero-fill, 32 bytes to the next named address; _g_0x008060d4; reached at 1 address(es); referenced by 10 objects, defined by 2 of them (a link duplicate: 0x004b479e, 0x004fa723)
#pragma bss_seg(".datz$008060d4")
extern "C" { char g_0x008060d4[32]; }   // 0x008060d4 zero-fill: placed by its section name
#pragma bss_seg()
