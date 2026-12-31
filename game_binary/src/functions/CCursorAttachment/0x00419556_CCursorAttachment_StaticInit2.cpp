// 0x00419556 static-init thunk of CCursorAttachment_c_tiEmpty2, the CUITextureInfo object at 0x00630368: calls its init 0x00419560, then jumps to its register
// function 0x00419580 (atexit of the destroy function 0x0041958c). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb084); one file per thunk in address order gives the table's order.
void __cdecl CCursorAttachment_DynamicInitializer2();   // init 0x00419560
void __cdecl CCursorAttachment_RegisterAtexit2();   // register 0x00419580

// 0x00419556
void __cdecl CCursorAttachment_StaticInit2() { CCursorAttachment_DynamicInitializer2(); CCursorAttachment_RegisterAtexit2(); }   // 0x00419580; 0x00419560; 0x00419556

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CCursorAttachment_InitSlot2)() = CCursorAttachment_StaticInit2;   // 0x00419556; 0x005fb084 (static-init table slot)
#pragma data_seg()
