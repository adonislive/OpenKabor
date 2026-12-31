// CBazaarWnd_data.cpp -- CBazaarWnd's data, each datum defined once under the exact name its callers spell.
// Placement at the address is a link step.
// C-name strings that one caller declares as a char array and another with a different type; a C
// name carries no type, so each is defined as the char[] text the binary holds. Multi-class: most referencing objects, tie ->
// the class of the lowest-address referencing function.
extern "C" {
}
// Short strings whose callers declare them int: the whole string + NUL lies inside the 4 bytes, so an
// int with the binary's 4 bytes owns all of it (the comment shows the text).
// Strings a caller declared as int / char, fixed in the caller: the caller now declares
// extern char g[], so its name is ?g@@3PADA; the bytes are the binary's, up to and including the NUL.
// Zero-filled buffers / tables / struct bases used by address: the decorated type, or an array running to
// the next named address (a C name: char[gap]); the size only places the datum, the binary stores no bytes here.
extern "C" {  }   // 0x00630160 .data zero-fill, 568 bytes to the next named address; _g_0x00630160; reached at 1 address(es); from 0x00406e6e
#pragma bss_seg(".datz$00630160")
extern "C" { char g_0x00630160[64]; }   // 0x00630160 zero-fill: placed by its section name (split: the objects after it have their own symbols, below)
#pragma bss_seg()
#pragma bss_seg(".datz$006301a0")
extern "C" { char CBazaarWnd_c_tiEmpty[24]; }   // 0x006301a0 CBazaarWnd's copy of c_tiEmpty (the Mac build's name for the per-file empty CUITextureInfo, 234 copies there) zero-fill: placed by its section name; its own symbol, split from g_0x00630160
#pragma bss_seg()
#pragma bss_seg(".datz$006301b8")
extern "C" { char CBazaarWnd_c_tiEmpty2[24]; }   // 0x006301b8 CBazaarWnd_c_tiEmpty2: a copy of c_tiEmpty (the Mac build's name for the per-file empty CUITextureInfo); a file of its own between CBazaarWnd and CBookWnd: only the inline CXWnd::GetWindowTextA 0x004082f6 sits between; named for CBazaarWnd, the named file before it zero-fill: placed by its section name; its own symbol, split from g_0x00630160
#pragma bss_seg()
#pragma bss_seg(".datz$006301d0")
extern "C" { char CBookWnd_c_tiEmpty[24]; }   // 0x006301d0 CBookWnd's copy of c_tiEmpty (the Mac build's name for the per-file empty CUITextureInfo, 234 copies there) zero-fill: placed by its section name; its own symbol, split from g_0x00630160
#pragma bss_seg()
#pragma bss_seg(".datz$006301e8")
extern "C" { char CBreathWnd_c_tiEmpty[24]; }   // 0x006301e8 CBreathWnd's copy of c_tiEmpty (the Mac build's name for the per-file empty CUITextureInfo, 234 copies there) zero-fill: placed by its section name; its own symbol, split from g_0x00630160
#pragma bss_seg()
#pragma bss_seg(".datz$00630200")
extern "C" { char CBuffWindow_c_tiEmpty[24]; }   // 0x00630200 CBuffWindow's copy of c_tiEmpty (the Mac build's name for the per-file empty CUITextureInfo, 234 copies there) zero-fill: placed by its section name; its own symbol, split from g_0x00630160
#pragma bss_seg()
#pragma bss_seg(".datz$00630218")
extern "C" { char CBugReportWnd_c_tiEmpty[24]; }   // 0x00630218 CBugReportWnd's copy of c_tiEmpty (the Mac build's name for the per-file empty CUITextureInfo, 234 copies there) zero-fill: placed by its section name; its own symbol, split from g_0x00630160
#pragma bss_seg()
#pragma bss_seg(".datz$00630230")
extern "C" { char CCastingWnd_c_tiEmpty[24]; }   // 0x00630230 CCastingWnd's copy of c_tiEmpty (the Mac build's name for the per-file empty CUITextureInfo, 234 copies there) zero-fill: placed by its section name; its own symbol, split from g_0x00630160
#pragma bss_seg()
#pragma bss_seg(".datz$00630248")
extern "C" { char CCastSpellWnd_c_tiEmpty[24]; }   // 0x00630248 CCastSpellWnd's copy of c_tiEmpty (the Mac build's name for the per-file empty CUITextureInfo, 234 copies there) zero-fill: placed by its section name; its own symbol, split from g_0x00630160
#pragma bss_seg()
#pragma bss_seg(".datz$00630260")
extern "C" { char CCharacterCreation_c_tiEmpty[24]; }   // 0x00630260 CCharacterCreation's copy of c_tiEmpty (the Mac build's name for the per-file empty CUITextureInfo, 234 copies there) zero-fill: placed by its section name; its own symbol, split from g_0x00630160
#pragma bss_seg()
#pragma bss_seg(".datz$00630278")
extern "C" { char CCharacterSelect_c_tiEmpty[24]; }   // 0x00630278 CCharacterSelect's copy of c_tiEmpty (the Mac build's name for the per-file empty CUITextureInfo, 234 copies there) zero-fill: placed by its section name; its own symbol, split from g_0x00630160
#pragma bss_seg()
#pragma bss_seg(".datz$00630290")
extern "C" { char CChatManager_c_tiEmpty[24]; }   // 0x00630290 CChatManager's copy of c_tiEmpty (the Mac build's name for the per-file empty CUITextureInfo, 234 copies there) zero-fill: placed by its section name; its own symbol, split from g_0x00630160
#pragma bss_seg()
#pragma bss_seg(".datz$006302a8")
extern "C" { char CChatWindow_c_tiEmpty[24]; }   // 0x006302a8 CChatWindow's copy of c_tiEmpty (the Mac build's name for the per-file empty CUITextureInfo, 234 copies there) zero-fill: placed by its section name; its own symbol, split from g_0x00630160
#pragma bss_seg()
#pragma bss_seg(".datz$006302c0")
extern "C" { char CColorPickerWnd_c_tiEmpty[24]; }   // 0x006302c0 CColorPickerWnd's copy of c_tiEmpty (the Mac build's name for the per-file empty CUITextureInfo, 234 copies there) zero-fill: placed by its section name; its own symbol, split from g_0x00630160
#pragma bss_seg()
#pragma bss_seg(".datz$006302d8")
extern "C" { char CCompassWnd_c_tiEmpty[24]; }   // 0x006302d8 CCompassWnd's copy of c_tiEmpty (the Mac build's name for the per-file empty CUITextureInfo, 234 copies there) zero-fill: placed by its section name; its own symbol, split from g_0x00630160
#pragma bss_seg()
#pragma bss_seg(".datz$006302f0")
extern "C" { char CConfirmationDialog_c_tiEmpty[24]; }   // 0x006302f0 CConfirmationDialog's copy of c_tiEmpty (the Mac build's name for the per-file empty CUITextureInfo, 234 copies there) zero-fill: placed by its section name; its own symbol, split from g_0x00630160
#pragma bss_seg()
#pragma bss_seg(".datz$00630308")
extern "C" { char CContainerMgr_c_tiEmpty[24]; }   // 0x00630308 CContainerMgr's copy of c_tiEmpty (the Mac build's name for the per-file empty CUITextureInfo, 234 copies there) zero-fill: placed by its section name; its own symbol, split from g_0x00630160
#pragma bss_seg()
#pragma bss_seg(".datz$00630320")
extern "C" { char CContainerWnd_c_tiEmpty[24]; }   // 0x00630320 CContainerWnd's copy of c_tiEmpty (the Mac build's name for the per-file empty CUITextureInfo, 234 copies there) zero-fill: placed by its section name; its own symbol, split from g_0x00630160
#pragma bss_seg()
#pragma bss_seg(".datz$00630338")
extern "C" { char CContextMenu_c_tiEmpty[24]; }   // 0x00630338 CContextMenu's copy of c_tiEmpty (the Mac build's name for the per-file empty CUITextureInfo, 234 copies there) zero-fill: placed by its section name; its own symbol, split from g_0x00630160
#pragma bss_seg()
#pragma bss_seg(".datz$00630350")
extern "C" { char CCursorAttachment_c_tiEmpty[24]; }   // 0x00630350 CCursorAttachment's copy of c_tiEmpty (the Mac build's name for the per-file empty CUITextureInfo, 234 copies there) zero-fill: placed by its section name; its own symbol, split from g_0x00630160
#pragma bss_seg()
#pragma bss_seg(".datz$00630368")
extern "C" { char CCursorAttachment_c_tiEmpty2[24]; }   // 0x00630368 CCursorAttachment_c_tiEmpty2: a copy of c_tiEmpty (the Mac build's name for the per-file empty CUITextureInfo); a file of its own after CCursorAttachment: only inline CTextureFont / CTextureAnimation helpers sit between; named for CCursorAttachment, the named file before it zero-fill: placed by its section name; its own symbol, split from g_0x00630160
#pragma bss_seg()
#pragma bss_seg(".datz$00630380")
extern "C" { char CEQSuiteTextureLoader_c_tiEmpty[24]; }   // 0x00630380 CEQSuiteTextureLoader_c_tiEmpty: a copy of c_tiEmpty (the Mac build's name for the per-file empty CUITextureInfo); its chain follows CEQSuiteTextureLoader's own functions zero-fill: placed by its section name; its own symbol, split from g_0x00630160
#pragma bss_seg()
extern "C" {  }   // 0x008079a4 .data zero-fill, 8 bytes to the next named address; _g_0x008079a4; reached at 1 address(es); from 0x00406b8f, 0x00548a59, 0x00559113
#pragma bss_seg(".datz$008079a4")
extern "C" { char g_0x008079a4[8]; }   // 0x008079a4 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$008079ac")
char g_0x008079ac;   // 0x008079ac zero-fill: placed by its section name
#pragma bss_seg()
// Stored C-name buffers / strings used by address: a C name carries no type; the datum runs to the next
// spelled address with the binary's bytes.
// Data placement (holefill.py): eqgame data no definition of ours covered, placed by name
extern "C" {  }   // 0x008079b0 zero-fill, 312 B no definition of ours covered (after ?g_0x008079ac@@3DA)
#pragma bss_seg(".datz$008079b0")
extern "C" { unsigned char g_0x008079b0[116]; }   // 0x008079b0 zero-fill: placed by its section name (split: the objects after it have their own symbols, below)
#pragma bss_seg()
#pragma bss_seg(".datz$00807a24")
extern "C" { unsigned char g_0x00807a24[128]; }   // 0x00807a24 zero-fill: placed by its section name; its own symbol, split from g_0x008079b0
#pragma bss_seg()
#pragma bss_seg(".datz$00807aa4")
extern "C" { unsigned char g_0x00807aa4[4]; }   // 0x00807aa4 zero-fill: placed by its section name; its own symbol, split from g_0x008079b0
#pragma bss_seg()
#pragma bss_seg(".datz$00807aa8")
extern "C" { unsigned char g_0x00807aa8[64]; }   // 0x00807aa8 zero-fill: placed by its section name; its own symbol, split from g_0x008079b0
#pragma bss_seg()
