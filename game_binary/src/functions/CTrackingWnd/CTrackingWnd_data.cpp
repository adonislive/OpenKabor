// CTrackingWnd_data.cpp -- CTrackingWnd's data, each datum defined once under the exact name its callers spell.
// Placement at the address is a link step.
// C names stored in .rdata: extern const inside extern "C" so each lands in .rdata like the binary
// (a C name carries no type or const); type = the one most referencing files declare (tie -> the lowest-address file).
extern "C" {
}
// Short strings whose callers declare them int: the whole string + NUL lies inside the 4 bytes, so an
// int with the binary's 4 bytes owns all of it (the comment shows the text).
__declspec(selectany) int g_0x005fe82c = 17234;   // 0x005fe82c; the bytes are the string "RC"; from 0x004382fe; SF
__declspec(selectany) int g_0x005fe830 = 17490;   // 0x005fe830; the bytes are the string "RD"; from 0x004382fe; SF
__declspec(selectany) int g_0x005fe838 = 68;   // 0x005fe838; the bytes are the string "D"; from 0x004382fe; SF
// Zero-filled names inside another name's range or a declared table: the callers compile identical only as
// separate variables (measured: one table + element macros changed EQ_DragItem::draw, 4344 -> 4379 B), so each is its own datum.
#pragma bss_seg(".datz$007989c8")
extern "C" { int g_0x007989c8; }   // 0x007989c8 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$007989cc")
extern "C" { int g_0x007989cc; }   // 0x007989cc zero-fill: placed by its section name
#pragma bss_seg()
// Zero-filled names the earlier groups held back: C++ type from the decoration; a C name carries no type,
// so its largest declared builtin type is used, any pointer (also function pointers) as void*.
extern "C" {  }   // 0x007989d0 .data zero-fill; _g_0x007989d0; from 0x0043851b, 0x00438d53, 0x00485464, 0x004f9b3b ... (callers declare: int; unsigned char)
#pragma bss_seg(".datz$007989d0")
extern "C" { int g_0x007989d0; }   // 0x007989d0 zero-fill: placed by its section name
#pragma bss_seg()
// Stored C-name buffers / strings used by address: a C name carries no type; the datum runs to the next
// spelled address with the binary's bytes.
// Data placement (holefill.py): eqgame data no definition of ours covered, placed by name
__declspec(selectany) extern const unsigned char g_0x005e6f5c[4] = {0x00,0x00,0x00,0x00};   // 0x005e6f5c .rdata, 4 B no definition of ours covered (after __real@4@4002a000000000000000)
