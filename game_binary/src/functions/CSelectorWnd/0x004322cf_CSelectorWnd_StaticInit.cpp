// 0x004322cf static-init thunk of the CUITextureInfo object at 0x00630650: calls its init 0x004322d9, then jumps to its register
// function 0x004322f9 (atexit of the destroy function 0x00432305). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb100); one file per thunk in address order gives the table's order.
void __cdecl CSelectorWnd_DynamicInitializer();   // init 0x004322d9
void __cdecl CSelectorWnd_RegisterAtexit();   // register 0x004322f9

// 0x004322cf
void __cdecl CSelectorWnd_StaticInit() { CSelectorWnd_DynamicInitializer(); CSelectorWnd_RegisterAtexit(); }   // 0x004322f9; 0x004322d9; 0x004322cf

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CSelectorWnd_InitSlot)() = CSelectorWnd_StaticInit;   // 0x004322cf; 0x005fb100 (static-init table slot)
#pragma data_seg()
