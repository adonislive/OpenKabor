// CStmlWnd_data.cpp -- CStmlWnd's data, each datum defined once under the exact name its callers spell.
// Placement at the address is a link step.
// Stored .data: the initial value is the binary's bytes at the address.
__declspec(selectany) int g_0x0062aa3c = 6;   // 0x0062aa3c .data stored (06 00 00 00); ?g_0x0062aa3c@@3HA; from 0x00581de0 ParseAmpersand (best guess: null_00000006h_0062aa3c)
// Names whose callers declare them inside a multi-line list or block; a name used by several
// classes goes to the class with the most referencing objects, a tie to the class of the lowest-address referencer.
// Strings a caller declared as int / char, fixed in the caller: the caller now declares
// extern char g[], so its name is ?g@@3PADA; the bytes are the binary's, up to and including the NUL.
// Zero-filled buffers / tables / struct bases used by address: the decorated type, or an array running to
// the next named address (a C name: char[gap]); the size only places the datum, the binary stores no bytes here.
// The HTML entity table 0x00809cb8..0x00809ce7 is now defined once, as g_0x00809cb8[6] in SAmpersandEntry/0x00581d40_SAmpersandEntry_SAmpersandEntry.cpp:
// Special data names: typed globals / a class static / C names the callers spell, defined once each.
                                                     // would add a dynamic initializer; these globals are raw storage 0x00581b20 fills in place
// Data placement (holefill.py): eqgame data no definition of ours covered, placed by name
extern "C" { __declspec(selectany) char string_06X[8] = "\"#%06X\""; }   // 0x0062aa40 .data, 8 B no definition of ours covered (after ?g_0x0062aa3c@@3HA); text '"#%06X"'; typed (text)
extern "C" { __declspec(selectany) char strings_AQUA[132] = "AQUA\0" "\0" "\0" "\0" "TEAL\0" "\0" "\0" "\0" "BLUE\0" "\0" "\0" "\0" "NAVY\0" "\0" "\0" "\0" "YELLOW\0" "\0" "OLIVE\0" "\0" "\0" "LIME\0" "\0" "\0" "\0" "GREEN\0" "\0" "\0" "FUCHSIA\0" "PURPLE\0" "\0" "RED\0" "MAROON\0" "\0" "WHITE\0" "\0" "\0" "GREY\0" "\0" "\0" "\0" "GRAY\0" "\0" "\0" "\0" "BLACK\0" "\0" "\0" "CENTER\0"; }   // 0x0062aa68 .data, 132 B no definition of ours covered (after ?g_0x0062aa58@@3PADA); typed (text)
extern "C" { __declspec(selectany) char strings_BLANK[16] = "_BLANK\0" "\0" "_SELF\0" "\0"; }   // 0x0062ab08 .data, 16 B no definition of ours covered (after ??_C@_02ODLH@LT?$AA@); typed (text)
extern "C" { __declspec(selectany) char strings_ALIGN[48] = "ALIGN\0" "\0" "\0" "BORDER\0" "\0" "CELLPADDING\0" "CELLSPACING\0" "SUMMARY"; }   // 0x0062ac74 .data, 48 B no definition of ours covered (after _g_0x0062ac6c); typed (text)
extern "C" { __declspec(selectany) char strings_Param[16] = "Param\0" "\0" "\0" "CParam\0"; }   // 0x0062acac .data, 16 B no definition of ours covered (after ?g_0x0062aca4@@3PADA); typed (text)
extern "C" {  }   // 0x00809ce8 zero-fill, 25 B no definition of ours covered (after _g_0x00809cb8)
// Data placement (packfix.py): containers for data at addresses that are not multiples of 4
extern "C" {  }   // 0x00809ce8..0x00809d04
#pragma bss_seg(".datz$00809ce8")
extern "C" { unsigned char CScreenPieceTemplate_c_tiEmpty[24]; }   // 0x00809ce8 CScreenPieceTemplate_c_tiEmpty: a copy of c_tiEmpty (the Mac build's name for the per-file empty CUITextureInfo); its chain follows the screen-piece template classes' code (CScreenPieceTemplate, their base, CStaticTextTemplate, CScreenTemplate ...); zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$00809d00")
extern "C" { unsigned char g_0x00809d00[4]; }   // 0x00809d00 zero-fill: placed by its section name; the end of the old g_0x00809ce8 block (28 bytes), split; CXMLSOMAllocLock_AtexitDestructor 0x00591a50's one-time flag 0x00809d01 is +0x1
#pragma bss_seg()
