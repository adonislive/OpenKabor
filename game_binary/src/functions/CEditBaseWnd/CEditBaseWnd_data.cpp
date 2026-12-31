// CEditBaseWnd_data.cpp -- CEditBaseWnd's data, each datum defined once under the exact name its callers spell.
// Placement at the address is a link step.
// g_EmptyTextureInfo (CUITextureInfo.h's alias): the CUITextureInfo object at 0x00630030 (Valid, Name, Width, Height, TextureSlot; built by 0x004042a0, destroyed by
// 0x004042cc, read in 0x004042ed, which declares it extern "C" CUITextureInfo). One C-linkage symbol (user
// C++ data names, one per field). Left on purpose: defined here as its 0x14 bytes -- a CUITextureInfo definition adds the
// compiler's own construction and atexit destruction (measured), which eqgame does in 0x004042a0 / 0x004042cc.
#pragma bss_seg(".datz$00630030")
extern "C" { unsigned char CUITexturePiece_c_tiEmpty[0x14]; }   // 0x00630030 CUITexturePiece_c_tiEmpty: this file's copy of c_tiEmpty (the Mac build's name for the per-file empty CUITextureInfo); CUITexturePiece's default constructor 0x004042ed, emitted in this file, copies it (CUITextureInfo.h: g_EmptyTextureInfo); the file itself sits between CAlarmWnd and CBankWnd and nothing names it; zero-fill, 0x14 B: placed by its section name
#pragma bss_seg()
// Data placement (holefill.py): eqgame data no definition of ours covered, placed by name
extern "C" {  }   // 0x00630044 zero-fill, 216 B no definition of ours covered (after the CUITextureInfo object at 0x00630030)
#pragma bss_seg(".datz$00630044")
extern "C" { unsigned char g_0x00630044[4]; }   // 0x00630044 zero-fill: placed by its section name (split: the objects after it have their own symbols, below)
#pragma bss_seg()
#pragma bss_seg(".datz$00630048")
extern "C" { unsigned char CAlarmWnd_c_tiEmpty2[24]; }   // 0x00630048 CAlarmWnd_c_tiEmpty2: a copy of c_tiEmpty (the Mac build's name for the per-file empty CUITextureInfo); a file of its own between CAlarmWnd and CBankWnd: only shared helpers or free functions sit between it and the chain before it (CTextureCell, CUITexturePiece helpers); named for CAlarmWnd, the named file before it zero-fill: placed by its section name; its own symbol, split from g_0x00630044
#pragma bss_seg()
#pragma bss_seg(".datz$00630060")
extern "C" { unsigned char CAlarmWnd_c_tiEmpty3[24]; }   // 0x00630060 CAlarmWnd_c_tiEmpty3: a copy of c_tiEmpty (the Mac build's name for the per-file empty CUITextureInfo); a file of its own between CAlarmWnd and CBankWnd, with no code of its own (its chain follows the one before it); named for CAlarmWnd zero-fill: placed by its section name; its own symbol, split from g_0x00630044
#pragma bss_seg()
#pragma bss_seg(".datz$00630078")
extern "C" { unsigned char CAlarmWnd_c_tiEmpty4[24]; }   // 0x00630078 CAlarmWnd_c_tiEmpty4: a copy of c_tiEmpty (the Mac build's name for the per-file empty CUITextureInfo); a file of its own between CAlarmWnd and CBankWnd, with no code of its own; named for CAlarmWnd zero-fill: placed by its section name; its own symbol, split from g_0x00630044
#pragma bss_seg()
#pragma bss_seg(".datz$00630090")
extern "C" { unsigned char CAlarmWnd_c_tiEmpty5[24]; }   // 0x00630090 CAlarmWnd_c_tiEmpty5: a copy of c_tiEmpty (the Mac build's name for the per-file empty CUITextureInfo); a file of its own between CAlarmWnd and CBankWnd, with no code of its own; named for CAlarmWnd zero-fill: placed by its section name; its own symbol, split from g_0x00630044
#pragma bss_seg()
#pragma bss_seg(".datz$006300a8")
extern "C" { unsigned char CAlarmWnd_c_tiEmpty6[24]; }   // 0x006300a8 CAlarmWnd_c_tiEmpty6: a copy of c_tiEmpty (the Mac build's name for the per-file empty CUITextureInfo); a file of its own between CAlarmWnd and CBankWnd, with no code of its own; named for CAlarmWnd zero-fill: placed by its section name; its own symbol, split from g_0x00630044
#pragma bss_seg()
#pragma bss_seg(".datz$006300c0")
extern "C" { unsigned char CAlarmWnd_c_tiEmpty7[24]; }   // 0x006300c0 CAlarmWnd_c_tiEmpty7: a copy of c_tiEmpty (the Mac build's name for the per-file empty CUITextureInfo); a file of its own between CAlarmWnd and CBankWnd, with no code of its own; named for CAlarmWnd zero-fill: placed by its section name; its own symbol, split from g_0x00630044
#pragma bss_seg()
#pragma bss_seg(".datz$006300d8")
extern "C" { unsigned char CAlarmWnd_c_tiEmpty8[24]; }   // 0x006300d8 CAlarmWnd_c_tiEmpty8: a copy of c_tiEmpty (the Mac build's name for the per-file empty CUITextureInfo); a file of its own between CAlarmWnd and CBankWnd, with no code of its own; named for CAlarmWnd zero-fill: placed by its section name; its own symbol, split from g_0x00630044
#pragma bss_seg()
#pragma bss_seg(".datz$006300f0")
extern "C" { unsigned char CBankWnd_c_tiEmpty[24]; }   // 0x006300f0 CBankWnd's copy of c_tiEmpty (the Mac build's name for the per-file empty CUITextureInfo, 234 copies there) zero-fill: placed by its section name; its own symbol, split from g_0x00630044
#pragma bss_seg()
#pragma bss_seg(".datz$00630108")
extern "C" { unsigned char CBazaarSearchWnd_c_tiEmpty[20]; }   // 0x00630108 CBazaarSearchWnd's copy of c_tiEmpty (the Mac build's name for the per-file empty CUITextureInfo, 234 copies there) zero-fill: placed by its section name; its own symbol, split from g_0x00630044
#pragma bss_seg()
