// CVideoModesWnd_data.cpp -- CVideoModesWnd's data, each datum defined once under the exact name its callers spell.
// Placement at the address is a link step.
#pragma bss_seg(".datz$0063ae88")
int g_0x0063ae88;   // 0x0063ae88 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$0063ae8c")
int g_0x0063ae8c;   // 0x0063ae8c zero-fill: placed by its section name
#pragma bss_seg()
// Stored .data: the initial value is the binary's bytes at the address.
__declspec(selectany) int g_0x005fe990 = 640;   // 0x005fe990 (80 02 00 00); ?g_0x005fe990@@3HA; from 0x0043b958 WndNotification, 0x0043bbe2 RestoreOldMode (s_iSavedWidth)
__declspec(selectany) int g_0x005fe994 = 480;   // 0x005fe994 (e0 01 00 00); ?g_0x005fe994@@3HA; from 0x0043b958 WndNotification, 0x0043bbe2 RestoreOldMode (s_iSavedHeight)
__declspec(selectany) int g_0x005fe998 = 16;   // 0x005fe998 (10 00 00 00); ?g_0x005fe998@@3HA; from 0x0043b958 WndNotification, 0x0043bbe2 RestoreOldMode (s_iSavedBitDepth)
// Strings a caller declared as int / char, fixed in the caller: the caller now declares
// extern char g[], so its name is ?g@@3PADA; the bytes are the binary's, up to and including the NUL.
// Zero-filled buffers / tables / struct bases used by address: the decorated type, or an array running to
// the next named address (a C name: char[gap]); the size only places the datum, the binary stores no bytes here.
extern "C" {  }   // 0x00630e88 .data zero-fill, 4 bytes to the next named address; _g_0x00630e88; reached at 6 address(es); from 0x0043b2eb, 0x0043b408, 0x0043b958
#pragma bss_seg(".datz$00630e88")
extern "C" { char g_0x00630e88[4]; }   // 0x00630e88 zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x007f97d0 .data zero-fill, 4 bytes to the next named address; _g_0x007f97d0; reached at 1 address(es); from 0x0043b408, 0x0043b958, 0x0043bbe2, 0x004a5171 ...
#pragma bss_seg(".datz$007f97d0")
extern "C" { char g_0x007f97d0[4]; }   // 0x007f97d0 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$00630e8c")
int g_0x00630e8c;   // 0x00630e8c zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x00630e90 .data zero-fill, 132 bytes to the next named address; _g_0x00630e90; reached at 4 address(es); from 0x0043b77a, 0x0043b958
#pragma bss_seg(".datz$00630e90")
extern "C" { char g_0x00630e90[132]; }   // 0x00630e90 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$00630f14")
int g_0x00630f14;   // 0x00630f14 zero-fill: placed by its section name
#pragma bss_seg()
// Data placement (holefill.py): eqgame data no definition of ours covered, placed by name
extern "C" {  }   // 0x00630f18 zero-fill, 40816 B no definition of ours covered (after ?g_0x00630f14@@3HA)
#pragma bss_seg(".datz$00630f18")
extern "C" { unsigned char g_0x00630f18[40816]; }   // 0x00630f18 zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x0063ae90 zero-fill, 20 B no definition of ours covered (after ?g_0x0063ae8c@@3HA)
#pragma bss_seg(".datz$0063ae90")
extern "C" { unsigned char CVideoModesWnd_c_tiEmpty2[20]; }   // 0x0063ae90 CVideoModesWnd_c_tiEmpty2: a copy of c_tiEmpty (the Mac build's name for the per-file empty CUITextureInfo); the second chain after CVideoModesWnd's own functions; only one c_tiEmpty per file is attested (Mac), so this static's real name is unknown zero-fill: placed by its section name
#pragma bss_seg()
