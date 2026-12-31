// CMerchantWnd_data.cpp -- CMerchantWnd's data, each datum defined once under the exact name its callers spell.
// Placement at the address is a link step.
// Strings a caller declared as int / char, fixed in the caller: the caller now declares
// extern char g[], so its name is ?g@@3PADA; the bytes are the binary's, up to and including the NUL.
// Zero-filled buffers / tables / struct bases used by address: the decorated type, or an array running to
// the next named address (a C name: char[gap]); the size only places the datum, the binary stores no bytes here.
extern "C" {  }   // 0x007986e0 .data zero-fill, 40 bytes to the next named address; _g_0x007986e0; reached at 1 address(es); from 0x00426c53, 0x00427ad6, 0x00427df8, 0x004ddf48 ...
#pragma bss_seg(".datz$007986e0")
extern "C" { char g_0x007986e0[40]; }   // 0x007986e0 zero-fill: placed by its section name
#pragma bss_seg()
// link duplicates, data: each name below was defined by several function files (their extern "C" definitions); the one definition is here; the callers' lines become extern declarations.
extern "C" {  }   // 0x0063d6b4 .data zero-fill, 4 bytes to the next named address; _g_0x0063d6b4; reached at 1 address(es); referenced by 15 objects, defined by 2 of them (a link duplicate: 0x00421d1e, 0x004dfc2a)
#pragma bss_seg(".datz$0063d6b4")
class CInvSlotMgr;
extern "C" { CInvSlotMgr* g_0x0063d6b4; }   // 0x0063d6b4 zero-fill: placed by its section name (the inventory slot manager pointer, as its callers declare it)
#pragma bss_seg()
extern "C" {  }   // 0x007f94f8 .data zero-fill, 4 bytes to the next named address; _g_0x007f94f8; reached at 1 address(es); referenced by 40 objects, defined by 4 of them (a link duplicate: 0x0043c8af, 0x0047f11d, 0x004ddf48, 0x00528e16)
#pragma bss_seg(".datz$007f94f8")
extern "C" { char g_0x007f94f8[4]; }   // 0x007f94f8 zero-fill: placed by its section name
#pragma bss_seg()
