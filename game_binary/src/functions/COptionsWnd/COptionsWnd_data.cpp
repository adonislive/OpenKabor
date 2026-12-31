// COptionsWnd_data.cpp -- COptionsWnd's data, each datum defined once under the exact name its callers spell.
// Placement at the address is a link step.
// Its stored char ?g_0x005fd6c8@@3DA is left undefined: its bytes start the text "UserColorDef...".
// C names stored in .rdata: extern const inside extern "C" so each lands in .rdata like the binary
// (a C name carries no type or const); type = the one most referencing files declare (tie -> the lowest-address file).
extern "C" {
__declspec(selectany) extern const float g_0x005e60d0 = 0.25f;   // 0x005e60d0 .rdata; from 0x0042a5e5, 0x0042bba3; RC: declared float / int; float in 1 of 2 files (tie -> lowest-address referencer)
__declspec(selectany) extern const float g_0x005e60d4 = 0.5f;   // 0x005e60d4 .rdata; from 0x0042a5e5, 0x0042bba3; RC: declared float / int; float in 1 of 2 files (tie -> lowest-address referencer)
__declspec(selectany) extern const float g_0x005e60d8 = 1.0f;   // 0x005e60d8 .rdata; from 0x0042a5e5, 0x0042bba3; RC: declared float / int; float in 1 of 2 files (tie -> lowest-address referencer)
__declspec(selectany) extern const float g_0x005e60dc = 2.0f;   // 0x005e60dc .rdata; from 0x0042a5e5, 0x0042bba3; RC: declared float / int; float in 1 of 2 files (tie -> lowest-address referencer)
__declspec(selectany) extern const float g_0x005e60e0 = 4.0f;   // 0x005e60e0 .rdata; from 0x0042a5e5, 0x0042bba3; RC: declared float / int; float in 1 of 2 files (tie -> lowest-address referencer)
__declspec(selectany) extern const float g_0x005e60e4 = 6.0f;   // 0x005e60e4 .rdata; from 0x0042a5e5, 0x0042bba3; RC: declared float / int; float in 1 of 2 files (tie -> lowest-address referencer)
__declspec(selectany) extern const float g_0x005e60e8 = 8.0f;   // 0x005e60e8 .rdata; from 0x0042a5e5, 0x0042bba3; RC: declared float / int; float in 1 of 2 files (tie -> lowest-address referencer)
__declspec(selectany) extern const float g_0x005e6208 = 0.200000003f;   // 0x005e6208 .rdata; from 0x0042bba3, 0x00476f70, 0x0054050c; RC: declared float / int; float in 2 of 3 files; MC 1 of 3 tie
}
// Strings a caller declared as int / char, fixed in the caller: the caller now declares
// extern char g[], so its name is ?g@@3PADA; the bytes are the binary's, up to and including the NUL.
// Zero-filled names inside another name's range or a declared table: the callers compile identical only as
// separate variables (measured: one table + element macros changed EQ_DragItem::draw, 4344 -> 4379 B), so each is its own datum.
#pragma bss_seg(".datz$00798ad8")
int g_0x00798ad8;   // 0x00798ad8 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$00798ae0")
int g_0x00798ae0;   // 0x00798ae0 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$00798ae4")
int g_0x00798ae4;   // 0x00798ae4 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$00798ae8")
int g_0x00798ae8;   // 0x00798ae8 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$00798af4")
extern "C" { int g_0x00798af4; }   // 0x00798af4 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$00798af8")
int g_0x00798af8;   // 0x00798af8 zero-fill: placed by its section name
#pragma bss_seg()
// Zero-filled buffers / tables / struct bases used by address: the decorated type, or an array running to
// the next named address (a C name: char[gap]); the size only places the datum, the binary stores no bytes here.
#pragma bss_seg(".datz$00798b0c")
int g_0x00798b0c;   // 0x00798b0c zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$00798c1c")
int g_0x00798c1c;   // 0x00798c1c zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$0079967c")
extern "C" { int g_0x0079967c; }   // 0x0079967c zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$00799680")
extern "C" { int g_0x00799680; }   // 0x00799680 zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x007cd84c .data zero-fill, 12 bytes to the next named address; _g_0x007cd84c; reached at 126 address(es); from 0x0042c4fb, 0x0042c6a3, 0x004322a2, 0x0046a5df ...
#pragma bss_seg(".datz$007cd84c")
extern "C" { int g_0x007cd84c[3]; }   // 0x007cd84c zero-fill: placed by its section name; g_PrimaryKeyMap (EQMisc.h): its first 3 ints, up to the next named slot 0x007cd858
#pragma bss_seg()
// .rdata zero constants: a C name in .rdata whose value is 0; extern const keeps it in .rdata.
extern "C" { __declspec(selectany) extern const float g_0x005e60cc = 0.0f; }   // 0x005e60cc .rdata 0.0f; _g_0x005e60cc; 0x0042a5e5 declares float, 0x0042bba3 int
// Held names (data H).
// Data placement (holefill.py): eqgame data no definition of ours covered, placed by name
__declspec(selectany) extern const unsigned char g_0x005e61f4[4] = {0x00,0x00,0x00,0x00};   // 0x005e61f4 .rdata, 4 B no definition of ours covered (after ??_7COptionsWnd@@6B@)
extern "C" {  }   // 0x00798c20 zero-fill, 16 B no definition of ours covered (after ?g_0x00798c1c@@3HA)
#pragma bss_seg(".datz$00798c20")
extern "C" { unsigned char g_0x00798c20[16]; }   // 0x00798c20 zero-fill: placed by its section name
#pragma bss_seg()
