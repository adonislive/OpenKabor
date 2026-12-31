// EQ_Columns_data.cpp -- EQ_Columns's data, each datum defined once under the exact name its callers spell.
// Placement at the address is a link step.
#pragma bss_seg(".datz$0063dc3c")
int g_0x0063dc3c;   // 0x0063dc3c zero-fill: placed by its section name
#pragma bss_seg()
// Strings a caller declared as int / char, fixed in the caller: the caller now declares
// extern char g[], so its name is ?g@@3PADA; the bytes are the binary's, up to and including the NUL.
// Zero-filled buffers / tables / struct bases used by address: the decorated type, or an array running to
// the next named address (a C name: char[gap]); the size only places the datum, the binary stores no bytes here.
#pragma bss_seg(".datz$00797420")
int* g_0x00797420;   // 0x00797420 zero-fill: placed by its section name
#pragma bss_seg()
// Data placement (holefill.py): eqgame data no definition of ours covered, placed by name
extern "C" { __declspec(selectany) char string_Solo[8] = "solo\0" "\0" "\0"; }   // 0x00607480 .data, 8 B no definition of ours covered (after ?g_0x00607478@@3PADA); typed (text)
extern "C" {  }   // 0x0063dc40 zero-fill, 16 B no definition of ours covered (after ?g_0x0063dc3c@@3HA)
#pragma bss_seg(".datz$0063dc40")
extern "C" { unsigned char g_0x0063dc40[16]; }   // 0x0063dc40 zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x00797424 zero-fill, 1856 B no definition of ours covered (after ?g_0x00797420@@3PAHA)
#pragma bss_seg(".datz$00797424")
extern "C" { unsigned char g_0x00797424[1856]; }   // 0x00797424 zero-fill: placed by its section name
#pragma bss_seg()
