// CInventoryWnd_data.cpp -- CInventoryWnd's data, each datum defined once under the exact name its callers spell.
// Placement at the address is a link step.
#pragma bss_seg(".datz$006304cc")
int g_0x006304cc;   // 0x006304cc zero-fill: placed by its section name
#pragma bss_seg()
// Strings a caller declared as int / char, fixed in the caller: the caller now declares
// extern char g[], so its name is ?g@@3PADA; the bytes are the binary's, up to and including the NUL.
// Data placement (holefill.py): eqgame data no definition of ours covered, placed by name
extern "C" {  }   // 0x006304d0 zero-fill, 44 B no definition of ours covered (after ?g_0x006304cc@@3HA)
#pragma bss_seg(".datz$006304d0")
extern "C" { unsigned char CInvSlot_c_tiEmpty[24]; }   // 0x006304d0 CInvSlot's copy of c_tiEmpty (the Mac build's name for the per-file empty CUITextureInfo, 234 copies there) zero-fill: placed by its section name (split: the objects after it have their own symbols, below)
#pragma bss_seg()
#pragma bss_seg(".datz$006304e8")
extern "C" { unsigned char CInvSlotMgr_c_tiEmpty[20]; }   // 0x006304e8 CInvSlotMgr's copy of c_tiEmpty (the Mac build's name for the per-file empty CUITextureInfo, 234 copies there) zero-fill: placed by its section name; its own symbol, split from g_0x006304d0
#pragma bss_seg()
