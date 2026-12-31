// CGaugeWnd_data.cpp -- CGaugeWnd's data, each datum defined once under the exact name its callers spell.
// Placement at the address is a link step.
#pragma bss_seg(".datz$0080a164")
char g_0x0080a164;   // 0x0080a164 zero-fill: placed by its section name
#pragma bss_seg()
// Stored .data strings (DSTR): the bytes are the binary's, up to and including the NUL.
// 0x0062c12c (?g_0x0062c12c@@3PADA, "" -- 1 zero byte, from 0x005c2d80) left undefined: VC6 put `char g[] = "";` in .bss
// (measured 04:21), the binary has it in stored .data -- this form cannot reproduce its section
// .rdata constants a caller declared without const: the caller now declares extern const T g, so
// its name is ?g@@3<T>B; extern const gives the definition external linkage and puts it in .rdata; the value is the binary's.
// Stored arrays the callers already spell as arrays: each runs to the next named address with
// the binary's bytes.
__declspec(selectany) char g_0x0062c12c[24] = {0x0,0x1,0x1,0x1,0x0,0x0,0x1,0x0,0x0,0x0,0x0,0x1,0x1,0x1,0x1,0x1,0x1,0x1,0x1,0x1,0x1,0x1,0x1,0x0};   // 0x0062c12c .data, 24 bytes to the next named address; ?g_0x0062c12c@@3PADA; from 0x005c2d80
// Data placement (holefill.py): eqgame data no definition of ours covered, placed by name
extern "C" {  }   // 0x0080a168 zero-fill, 116 B no definition of ours covered (after ?g_0x0080a164@@3DA)
#pragma bss_seg(".datz$0080a168")
extern "C" { unsigned char CCheckBoxWnd_sm_bdtCheck[48]; }   // 0x0080a168 CCheckBoxWnd::sm_bdtCheck (MMOBUGS EQClasses.h:1198, Mac), the check template; zero-fill: placed by its section name (the objects after it have their own symbols, below)
#pragma bss_seg()
#pragma bss_seg(".datz$0080a198")
extern "C" { unsigned char CGaugeWnd_c_tiEmpty[24]; }   // 0x0080a198 CGaugeWnd's copy of c_tiEmpty (the Mac build's name for the per-file empty CUITextureInfo, 234 copies there) zero-fill: placed by its section name; its own symbol, split from CCheckBoxWnd_sm_bdtCheck
#pragma bss_seg()
#pragma bss_seg(".datz$0080a1b0")
extern "C" { unsigned char CCheckBoxWnd_c_tiEmpty[24]; }   // 0x0080a1b0 CCheckBoxWnd_c_tiEmpty: a copy of c_tiEmpty (the Mac build's name for the per-file empty CUITextureInfo); its chain follows CCheckBoxWnd's own functions (HandleLButtonDown 0x005c3480) zero-fill: placed by its section name; its own symbol, split from CCheckBoxWnd_sm_bdtCheck
#pragma bss_seg()
#pragma bss_seg(".datz$0080a1c8")
extern "C" { unsigned char CClickStickInfo_c_tiEmpty[20]; }   // 0x0080a1c8 CClickStickInfo's copy of c_tiEmpty (the Mac build's name for the per-file empty CUITextureInfo; Mac ClickStickInfo.o has its own static init); the chain after CClickStickInfo's constructor 0x005c3530 and destructor 0x005c3590 zero-fill: placed by its section name; its own symbol, split from CCheckBoxWnd_sm_bdtCheck
#pragma bss_seg()
