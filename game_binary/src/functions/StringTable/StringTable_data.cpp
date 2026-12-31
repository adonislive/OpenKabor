// StringTable_data.cpp -- StringTable's data, each datum defined once under the exact name its callers spell.
// Placement at the address is a link step.
// Strings a caller declared as int / char, fixed in the caller: the caller now declares
// extern char g[], so its name is ?g@@3PADA; the bytes are the binary's, up to and including the NUL.
// Zero-filled buffers / tables / struct bases used by address: the decorated type, or an array running to
// the next named address (a C name: char[gap]); the size only places the datum, the binary stores no bytes here.
#pragma bss_seg(".datz$00805cb4")
char g_0x00805cb4;   // 0x00805cb4 zero-fill: placed by its section name
#pragma bss_seg()
// Pointer-table entries: the entry is a real pointer to the string it points at in the binary; the string
// is defined once under its own address name (no caller spells it; only the entry reaches it). The link resolves each to the binary's value.
__declspec(selectany) char* g_0x00622f08 = "ERROR: String not found.";   // 0x00622f08 .data, value 0x00623040; ?g_0x00622f08@@3PADA; from 0x00550efe
// Data placement (holefill.py): eqgame data no definition of ours covered, placed by name
extern "C" {  }   // 0x00805cb8 zero-fill, 1052 B no definition of ours covered (after ?g_0x00805cb4@@3DA)
#pragma bss_seg(".datz$00805cb8")
extern "C" { unsigned char g_0x00805cb8[1052]; }   // 0x00805cb8 zero-fill: placed by its section name
#pragma bss_seg()
