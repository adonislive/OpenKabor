// 0x00406878 static-init thunk of the CUITextureInfo object at 0x00630108: calls its init 0x00406882, then jumps to its register
// function 0x004068a2 (atexit of the destroy function 0x004068ae). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb034); one file per thunk in address order gives the table's order.
void __cdecl CBazaarSearchWnd_DynamicInitializer();   // init 0x00406882
void __cdecl CBazaarSearchWnd_RegisterAtexit();   // register 0x004068a2

// 0x00406878
void __cdecl CBazaarSearchWnd_StaticInit() { CBazaarSearchWnd_DynamicInitializer(); CBazaarSearchWnd_RegisterAtexit(); }   // 0x004068a2; 0x00406882; 0x00406878

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CBazaarSearchWnd_InitSlot)() = CBazaarSearchWnd_StaticInit;   // 0x00406878; 0x005fb034 (static-init table slot)
#pragma data_seg()
