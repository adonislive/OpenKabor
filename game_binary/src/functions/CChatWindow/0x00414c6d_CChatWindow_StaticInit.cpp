// 0x00414c6d static-init thunk of the CUITextureInfo object at 0x006302a8: calls its init 0x00414c77, then jumps to its register
// function 0x00414c97 (atexit of the destroy function 0x00414ca3). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb064); one file per thunk in address order gives the table's order.
void __cdecl CChatWindow_DynamicInitializer();   // init 0x00414c77
void __cdecl CChatWindow_RegisterAtexit();   // register 0x00414c97

// 0x00414c6d
void __cdecl CChatWindow_StaticInit() { CChatWindow_DynamicInitializer(); CChatWindow_RegisterAtexit(); }   // 0x00414c97; 0x00414c77; 0x00414c6d

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CChatWindow_InitSlot)() = CChatWindow_StaticInit;   // 0x00414c6d; 0x005fb064 (static-init table slot)
#pragma data_seg()
