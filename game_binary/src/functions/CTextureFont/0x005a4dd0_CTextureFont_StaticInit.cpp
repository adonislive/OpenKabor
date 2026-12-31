#pragma optimize("t", on)   // eqgame compiled this static-init thunk /Ot (16-byte aligned, 0x90-padded: its initializer starts at +16)
// 0x005a4dd0 static-init thunk of CTextureFont_c_tiEmpty, the CUITextureInfo object at 0x0080a028: calls its init 0x005a4de0, then jumps to its register
// function 0x005a4e00 (atexit of the destroy function 0x005a4e10). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb20c); one file per thunk in address order gives the table's order.
void __cdecl CTextureFont_DynamicInitializer();   // init 0x005a4de0
void __cdecl CTextureFont_RegisterAtexit();   // register 0x005a4e00

// 0x005a4dd0
void __cdecl CTextureFont_StaticInit() { CTextureFont_DynamicInitializer(); CTextureFont_RegisterAtexit(); }   // 0x005a4e00; 0x005a4de0; 0x005a4dd0

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CTextureFont_InitSlot)() = CTextureFont_StaticInit;   // 0x005a4dd0; 0x005fb20c (static-init table slot)
#pragma data_seg()
