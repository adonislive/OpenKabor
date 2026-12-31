// 0x004082b6 static-init thunk of CBazaarWnd_c_tiEmpty, the CUITextureInfo object at 0x006301a0: calls its init 0x004082c0, then jumps to its register
// function 0x004082e0 (atexit of the destroy function 0x004082ec). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb038); one file per thunk in address order gives the table's order.
void __cdecl CBazaarWnd_DynamicInitializer();   // init 0x004082c0
void __cdecl CBazaarWnd_RegisterAtexit();   // register 0x004082e0

// 0x004082b6
void __cdecl CBazaarWnd_StaticInit() { CBazaarWnd_DynamicInitializer(); CBazaarWnd_RegisterAtexit(); }   // 0x004082e0; 0x004082c0; 0x004082b6

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CBazaarWnd_InitSlot)() = CBazaarWnd_StaticInit;   // 0x004082b6; 0x005fb038 (static-init table slot)
#pragma data_seg()
