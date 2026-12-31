// 0x0041377b static-init thunk of CChatManager_c_tiEmpty, the CUITextureInfo object at 0x00630290: calls its init 0x00413785, then jumps to its register
// function 0x004137a5 (atexit of the destroy function 0x004137b1). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb060); one file per thunk in address order gives the table's order.
void __cdecl CChatManager_DynamicInitializer();   // init 0x00413785
void __cdecl CChatManager_RegisterAtexit();   // register 0x004137a5

// 0x0041377b
void __cdecl CChatManager_StaticInit() { CChatManager_DynamicInitializer(); CChatManager_RegisterAtexit(); }   // 0x004137a5; 0x00413785; 0x0041377b

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CChatManager_InitSlot)() = CChatManager_StaticInit;   // 0x0041377b; 0x005fb060 (static-init table slot)
#pragma data_seg()
