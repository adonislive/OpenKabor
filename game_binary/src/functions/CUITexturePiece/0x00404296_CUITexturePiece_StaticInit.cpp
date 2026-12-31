// 0x00404296 static-init thunk of CUITexturePiece_c_tiEmpty, the CUITextureInfo object at 0x00630030: calls its init 0x004042a0, then jumps to its register
// function 0x004042c0 (atexit of the destroy function 0x004042cc). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb010); one file per thunk in address order gives the table's order.
void __cdecl CUITexturePiece_DynamicInitializer();   // init 0x004042a0
void __cdecl CUITexturePiece_RegisterAtexit();   // register 0x004042c0

// 0x00404296
void __cdecl CUITexturePiece_StaticInit() { CUITexturePiece_DynamicInitializer(); CUITexturePiece_RegisterAtexit(); }   // 0x004042c0; 0x004042a0; 0x00404296

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CUITexturePiece_InitSlot)() = CUITexturePiece_StaticInit;   // 0x00404296; 0x005fb010 (static-init table slot)
#pragma data_seg()
