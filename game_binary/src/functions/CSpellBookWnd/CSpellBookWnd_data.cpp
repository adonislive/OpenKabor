// CSpellBookWnd_data.cpp -- CSpellBookWnd's data, each datum defined once under the exact name its callers spell.
// Placement at the address is a link step.
#pragma bss_seg(".datz$006306dc")
int g_0x006306dc;   // 0x006306dc zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$006306e0")
int g_0x006306e0;   // 0x006306e0 zero-fill: placed by its section name
#pragma bss_seg()
// Stored .data: the initial value is the binary's bytes at the address.
__declspec(selectany) int g_0x005fe5f4 = -1;   // 0x005fe5f4 (ff ff ff ff); ?g_0x005fe5f4@@3HA; from 0x004352ff UpdateSpellBookDisplay (best guess: null_FFFFFFFFh_005fe5f4)
// .rdata constants a caller declared without const: the caller now declares extern const T g, so
// its name is ?g@@3<T>B; extern const gives the definition external linkage and puts it in .rdata; the value is the binary's.
__declspec(selectany) extern const double g_0x005e6f50 = 3.03031;   // 0x005e6f50 .rdata (bytes 20ef552b133e0840); ?g_0x005e6f50@@3NB; from 0x0043600d
__declspec(selectany) extern const float g_0x005e5ba4 = 0.001f;   // 0x005e5ba4 .rdata (bytes 6f12833a); ?g_0x005e5ba4@@3MB; shared by 0x0043600d, 0x0044fe20 (callers were extern float; DR1 unit 8b)
// Zero-filled buffers / tables / struct bases used by address: the decorated type, or an array running to
// the next named address (a C name: char[gap]); the size only places the datum, the binary stores no bytes here.
extern "C" {  }   // 0x00630398 .data zero-fill, 4 bytes to the next named address; _g_0x00630398; reached at 1 address(es); from 0x004195a0, 0x004358ac, 0x004358da, 0x00435ba8 ...
#pragma bss_seg(".datz$00630398")
extern "C" { char g_0x00630398[0x18]; }   // 0x00630398 zero-fill: placed by its section name; g_DrawHandler (EQMisc.h), a CEQSuiteTextureLoader (0x18 bytes; its World member is 0x0063039c). Storage, not the class: the class's ArrayClass member gives it a constructor, and DrawHandler_DynamicInitializer (0x004195a0) constructs it
#pragma bss_seg()
extern "C" {  }   // 0x007f9908 .data zero-fill, 4 bytes to the next named address; _g_0x007f9908; reached at 1 address(es); from 0x004358da, 0x00435ba8, 0x005493e8, 0x0054999c
#pragma bss_seg(".datz$007f9908")
extern "C" { char g_0x007f9908[4]; }   // 0x007f9908 zero-fill: placed by its section name
#pragma bss_seg()
// Tables the callers once spelled as their first element: callers now spell extern T g[]; the
// table runs to the next spelled address with the binary's bytes.
// Data placement (holefill.py): eqgame data no definition of ours covered, placed by name
extern "C" { __declspec(selectany) char strings_UIErrorLogCreatedAt[44] = "UIErrorLog created at %s\0" "\0" "\0" "\0" "UIErrors.txt\0" "\0" "\0"; }   // 0x005fe6a8 .data, 44 B no definition of ours covered (after ?g_0x005fe698@@3PADA); typed (text)
extern "C" {  }   // 0x006306e4 zero-fill, 52 B no definition of ours covered (after ?g_0x006306e0@@3HA)
#pragma bss_seg(".datz$006306e4")
extern "C" { unsigned char g_0x006306e4[4]; }   // 0x006306e4 zero-fill: placed by its section name (split: the objects after it have their own symbols, below)
#pragma bss_seg()
#pragma bss_seg(".datz$006306e8")
extern "C" { unsigned char CSpellBookWnd_c_tiEmpty2[24]; }   // 0x006306e8 CSpellBookWnd_c_tiEmpty2: a copy of c_tiEmpty (the Mac build's name for the per-file empty CUITextureInfo); the second chain after CSpellBookWnd's own functions; only one c_tiEmpty per file is attested (Mac), so this static's real name is unknown zero-fill: placed by its section name; its own symbol, split from g_0x006306e4
#pragma bss_seg()
#pragma bss_seg(".datz$00630700")
extern "C" { unsigned char Suite_EQ_c_tiEmpty[24]; }   // 0x00630700 Suite_EQ_c_tiEmpty: the Suite_EQ module's copy of c_tiEmpty (the Mac build's name for the per-file empty CUITextureInfo); it starts that module's data, and the module's chain 0x004376cb ends its code; it was CSpellBookWnd_c_tiEmpty3, named for the file before it; still defined here, its address unchanged zero-fill: placed by its section name; its own symbol, split from g_0x006306e4
#pragma bss_seg()
