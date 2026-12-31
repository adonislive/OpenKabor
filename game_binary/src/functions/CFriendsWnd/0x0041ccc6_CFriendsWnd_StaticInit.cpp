// 0x0041ccc6 static-init thunk of the CUITextureInfo object at 0x00630410: calls its init 0x0041ccd0, then jumps to its register
// function 0x0041ccf0 (atexit of the destroy function 0x0041ccfc). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb0a0); one file per thunk in address order gives the table's order.
void __cdecl CFriendsWnd_DynamicInitializer();   // init 0x0041ccd0
void __cdecl CFriendsWnd_RegisterAtexit();   // register 0x0041ccf0

// 0x0041ccc6
void __cdecl CFriendsWnd_StaticInit() { CFriendsWnd_DynamicInitializer(); CFriendsWnd_RegisterAtexit(); }   // 0x0041ccf0; 0x0041ccd0; 0x0041ccc6

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CFriendsWnd_InitSlot)() = CFriendsWnd_StaticInit;   // 0x0041ccc6; 0x005fb0a0 (static-init table slot)
#pragma data_seg()
