// 0x0042e739 static-init thunk of the CUITextureInfo object at 0x006305c0: calls its init 0x0042e743, then jumps to its register
// function 0x0042e763 (atexit of the destroy function 0x0042e76f). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb0e8); one file per thunk in address order gives the table's order.
void __cdecl CPetitionQWnd_DynamicInitializer();   // init 0x0042e743
void __cdecl CPetitionQWnd_RegisterAtexit();   // register 0x0042e763

// 0x0042e739
void __cdecl CPetitionQWnd_StaticInit() { CPetitionQWnd_DynamicInitializer(); CPetitionQWnd_RegisterAtexit(); }   // 0x0042e763; 0x0042e743; 0x0042e739

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CPetitionQWnd_InitSlot)() = CPetitionQWnd_StaticInit;   // 0x0042e739; 0x005fb0e8 (static-init table slot)
#pragma data_seg()
