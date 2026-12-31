// 0x00426d0c static-init thunk of the CUITextureInfo object at 0x00630530: calls its init 0x00426d16, then jumps to its register
// function 0x00426d36 (atexit of the destroy function 0x00426d42). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb0d0); one file per thunk in address order gives the table's order.
void __cdecl CLootWnd_DynamicInitializer();   // init 0x00426d16
void __cdecl CLootWnd_RegisterAtexit();   // register 0x00426d36

// 0x00426d0c
void __cdecl CLootWnd_StaticInit() { CLootWnd_DynamicInitializer(); CLootWnd_RegisterAtexit(); }   // 0x00426d36; 0x00426d16; 0x00426d0c

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CLootWnd_InitSlot)() = CLootWnd_StaticInit;   // 0x00426d0c; 0x005fb0d0 (static-init table slot)
#pragma data_seg()
