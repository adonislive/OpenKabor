// 0x00408325 static-init thunk of CBazaarWnd_c_tiEmpty2, the CUITextureInfo object at 0x006301b8: calls its init 0x0040832f, then jumps to its register
// function 0x0040834f (atexit of the destroy function 0x0040835b). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb03c); one file per thunk in address order gives the table's order.
void __cdecl CBazaarWnd_DynamicInitializer2();   // init 0x0040832f
void __cdecl CBazaarWnd_RegisterAtexit2();   // register 0x0040834f

// 0x00408325
void __cdecl CBazaarWnd_StaticInit2() { CBazaarWnd_DynamicInitializer2(); CBazaarWnd_RegisterAtexit2(); }   // 0x0040834f; 0x0040832f; 0x00408325

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CBazaarWnd_InitSlot2)() = CBazaarWnd_StaticInit2;   // 0x00408325; 0x005fb03c (static-init table slot)
#pragma data_seg()
