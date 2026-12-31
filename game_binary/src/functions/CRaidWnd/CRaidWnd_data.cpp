// CRaidWnd_data.cpp -- CRaidWnd's data, each datum defined once under the exact name its callers spell.
// Placement at the address is a link step.
#pragma bss_seg(".datz$0063b3a4")
int g_0x0063b3a4;   // 0x0063b3a4 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$0063b3a8")
int g_0x0063b3a8;   // 0x0063b3a8 zero-fill: placed by its section name
#pragma bss_seg()
// Strings a caller declared as int / char, fixed in the caller: the caller now declares
// extern char g[], so its name is ?g@@3PADA; the bytes are the binary's, up to and including the NUL.
// Data placement (holefill.py): eqgame data no definition of ours covered, placed by name
extern "C" { __declspec(selectany) char string_CRaidWndSetPlayerClassColorPlayerNotFoun[56] = "CRaidWnd::SetPlayerClassColor - player not found, %s\0" "\0" "\0"; }   // 0x005fe280 .data, 56 B no definition of ours covered (after ?g_0x005fe230@@3PADA); text 'CRaidWnd::SetPlayerClassColor - player not found, %s'; typed (text)
extern "C" {  }   // 0x0063b3ac zero-fill, 24 B no definition of ours covered (after ?g_0x0063b3a8@@3HA)
#pragma bss_seg(".datz$0063b3ac")
extern "C" { unsigned char g_0x0063b3ac[4]; }   // 0x0063b3ac zero-fill: placed by its section name (split: the objects after it have their own symbols, below)
#pragma bss_seg()
#pragma bss_seg(".datz$0063b3b0")
extern "C" { unsigned char CRaid_c_tiEmpty2[20]; }   // 0x0063b3b0 CRaid_c_tiEmpty2: a copy of c_tiEmpty (the Mac build's name for the per-file empty CUITextureInfo); a file of its own after CRaid: the free DialogFunc 0x0049eba9 / showErrorDialog 0x0049eb7f sit between; named for CRaid, the named file before it zero-fill: placed by its section name; its own symbol, split from g_0x0063b3ac
#pragma bss_seg()
