// 0x004eeeff static-init thunk of EQItemList_c_tiEmpty, the CUITextureInfo object at 0x007849b8: calls its init 0x004eef09, then jumps to its register
// function 0x004eef29 (atexit of the destroy function 0x004eef35). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb15c); one file per thunk in address order gives the table's order.
void __cdecl EQItemList_DynamicInitializer();   // init 0x004eef09
void __cdecl EQItemList_RegisterAtexit();   // register 0x004eef29

// 0x004eeeff
void __cdecl EQItemList_StaticInit() { EQItemList_DynamicInitializer(); EQItemList_RegisterAtexit(); }   // 0x004eef29; 0x004eef09; 0x004eeeff

#pragma data_seg(".CRT$XCU")
static void (__cdecl *EQItemList_InitSlot)() = EQItemList_StaticInit;   // 0x004eeeff; 0x005fb15c (static-init table slot)
#pragma data_seg()
