// 0x0043909a static-init thunk of the CUITextureInfo object at 0x00630e28: calls its init 0x004390a4, then jumps to its register
// function 0x004390c4 (atexit of the destroy function 0x004390d0). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb12c); one file per thunk in address order gives the table's order.
void __cdecl CTrackingWnd_DynamicInitializer();   // init 0x004390a4
void __cdecl CTrackingWnd_RegisterAtexit();   // register 0x004390c4

// 0x0043909a
void __cdecl CTrackingWnd_StaticInit() { CTrackingWnd_DynamicInitializer(); CTrackingWnd_RegisterAtexit(); }   // 0x004390c4; 0x004390a4; 0x0043909a

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CTrackingWnd_InitSlot)() = CTrackingWnd_StaticInit;   // 0x0043909a; 0x005fb12c (static-init table slot)
#pragma data_seg()
