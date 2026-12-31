// 0x004b8cf2 static-init thunk of AltAdvManager_c_tiEmpty, the CUITextureInfo object at 0x0063d748: calls its init 0x004b8cfc, then jumps to its register
// function 0x004b8d1c (atexit of the destroy function 0x004b8d28). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb150); one file per thunk in address order gives the table's order.
void __cdecl AltAdvManager_DynamicInitializer();   // init 0x004b8cfc
void __cdecl AltAdvManager_RegisterAtexit();   // register 0x004b8d1c

// 0x004b8cf2
void __cdecl AltAdvManager_StaticInit() { AltAdvManager_DynamicInitializer(); AltAdvManager_RegisterAtexit(); }   // 0x004b8d1c; 0x004b8cfc; 0x004b8cf2

#pragma data_seg(".CRT$XCU")
static void (__cdecl *AltAdvManager_InitSlot)() = AltAdvManager_StaticInit;   // 0x004b8cf2; 0x005fb150 (static-init table slot)
#pragma data_seg()
