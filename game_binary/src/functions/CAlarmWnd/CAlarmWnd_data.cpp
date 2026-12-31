// CAlarmWnd_data.cpp -- CAlarmWnd's data, each datum defined once under the exact name its callers spell.
// Placement at the address is a link step.
#pragma bss_seg(".datz$00807df4")
int g_0x00807df4;   // 0x00807df4 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$00807e00")
int g_0x00807e00;   // 0x00807e00 zero-fill: placed by its section name
#pragma bss_seg()
// Names used by several classes: most referencing objects, tie -> lowest-address referencer.
#pragma bss_seg(".datz$00807414")
char g_0x00807414;   // 0x00807414 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$008090a4")
int g_0x008090a4;   // 0x008090a4 zero-fill: placed by its section name
#pragma bss_seg()
// Strings a caller declared as int / char, fixed in the caller: the caller now declares
// extern char g[], so its name is ?g@@3PADA; the bytes are the binary's, up to and including the NUL.
// Zero-filled buffers / tables / struct bases used by address: the decorated type, or an array running to
// the next named address (a C name: char[gap]); the size only places the datum, the binary stores no bytes here.
extern "C" {  }   // 0x0080640c .data zero-fill, 4 bytes to the next named address; _g_0x0080640c; reached at 1 address(es); from 0x00403dc9, 0x00403f34, 0x004f4e19, 0x00559c87
#pragma bss_seg(".datz$0080640c")
extern "C" { char g_0x0080640c[4]; }   // 0x0080640c zero-fill: placed by its section name
#pragma bss_seg()
