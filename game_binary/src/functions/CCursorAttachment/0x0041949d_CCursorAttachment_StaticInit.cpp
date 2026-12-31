// 0x0041949d static-init thunk of the CUITextureInfo object at 0x00630350: calls its init 0x004194a7, then jumps to its register
// function 0x004194c7 (atexit of the destroy function 0x004194d3). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb080); one file per thunk in address order gives the table's order.
void __cdecl CCursorAttachment_DynamicInitializer();   // init 0x004194a7
void __cdecl CCursorAttachment_RegisterAtexit();   // register 0x004194c7

// 0x0041949d
void __cdecl CCursorAttachment_StaticInit() { CCursorAttachment_DynamicInitializer(); CCursorAttachment_RegisterAtexit(); }   // 0x004194c7; 0x004194a7; 0x0041949d

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CCursorAttachment_InitSlot)() = CCursorAttachment_StaticInit;   // 0x0041949d; 0x005fb080 (static-init table slot)
#pragma data_seg()
