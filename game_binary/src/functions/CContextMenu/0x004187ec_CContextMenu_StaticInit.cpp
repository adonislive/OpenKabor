// 0x004187ec static-init thunk of the CUITextureInfo object at 0x00630338: calls its init 0x004187f6, then jumps to its register
// function 0x00418816 (atexit of the destroy function 0x00418822). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb07c); one file per thunk in address order gives the table's order.
void __cdecl CContextMenu_DynamicInitializer();   // init 0x004187f6
void __cdecl CContextMenu_RegisterAtexit();   // register 0x00418816

// 0x004187ec
void __cdecl CContextMenu_StaticInit() { CContextMenu_DynamicInitializer(); CContextMenu_RegisterAtexit(); }   // 0x00418816; 0x004187f6; 0x004187ec

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CContextMenu_InitSlot)() = CContextMenu_StaticInit;   // 0x004187ec; 0x005fb07c (static-init table slot)
#pragma data_seg()
