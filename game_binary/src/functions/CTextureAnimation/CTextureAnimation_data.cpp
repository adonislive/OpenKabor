extern "C" unsigned char g_0x00809d78[];   // container of the data around 0x00809d78
// CTextureAnimation_data.cpp -- CTextureAnimation's data, each datum defined once under the exact name its callers spell.
// Placement at the address is a link step.
// Strings the callers once spelled const but the binary keeps writable in .data: callers now spell
// extern char g[]; the datum runs to the next spelled address with the binary's bytes.
// Data placement (holefill.py): eqgame data no definition of ours covered, placed by name
extern "C" {  }   // 0x00809d7c zero-fill, 4 B no definition of ours covered (after ?g_0x00809d79@@3DA)
#pragma bss_seg(".datz$00809d7c")
extern "C" { unsigned char g_0x00809d7c[4]; }   // 0x00809d7c zero-fill: placed by its section name
#pragma bss_seg()
// Data placement (packfix.py): containers for data at addresses that are not multiples of 4
extern "C" {  }   // 0x00809d78..0x00809d7c
#pragma bss_seg(".datz$00809d78")
extern "C" { unsigned char g_0x00809d78[4]; }   // 0x00809d78 zero-fill: placed by its section name
#pragma bss_seg()
