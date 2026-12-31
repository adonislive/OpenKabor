// CTradeWnd_data.cpp -- CTradeWnd's data, each datum defined once under the exact name its callers spell.
// Placement at the address is a link step.
// Strings a caller declared as int / char, fixed in the caller: the caller now declares
// extern char g[], so its name is ?g@@3PADA; the bytes are the binary's, up to and including the NUL.
// Zero-filled names the earlier groups held back: C++ type from the decoration; a C name carries no type,
// so its largest declared builtin type is used, any pointer (also function pointers) as void*.
extern "C" {  }   // 0x0063d678 .data zero-fill; _g_0x0063d678; from 0x00421e48, 0x004392c9, 0x004393a7, 0x0043971d ... (callers declare: GiveWnd_act*; GiveWnd_d*; int)
#pragma bss_seg(".datz$0063d678")
extern "C" { void* g_0x0063d678; }   // 0x0063d678 zero-fill: placed by its section name
#pragma bss_seg()
// link duplicates, data: each name below was defined by several function files (their extern "C" definitions); the one definition is here; the callers' lines become extern declarations.
extern "C" {  }   // 0x0063d668 .data zero-fill, 4 bytes to the next named address; _g_0x0063d668; reached at 1 address(es); referenced by 23 objects, defined by 3 of them (a link duplicate: 0x004e7075, 0x004e7231, 0x00528e16)
#pragma bss_seg(".datz$0063d668")
extern "C" { char g_0x0063d668[4]; }   // 0x0063d668 zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x007f94c8 .data zero-fill, 4 bytes to the next named address; _g_0x007f94c8; reached at 1 address(es); referenced by 30 objects, defined by 2 of them (a link duplicate: 0x004e7231, 0x00528e16)
#pragma bss_seg(".datz$007f94c8")
extern "C" { char g_0x007f94c8[4]; }   // 0x007f94c8 zero-fill: placed by its section name
#pragma bss_seg()
