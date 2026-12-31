// 0x00426179 static-init thunk of the CUITextureInfo object at 0x00630518: calls its init 0x00426183, then jumps to its register
// function 0x004261a3 (atexit of the destroy function 0x004261af). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb0cc); one file per thunk in address order gives the table's order.
void __cdecl CLoadskinWnd_DynamicInitializer();   // init 0x00426183
void __cdecl CLoadskinWnd_RegisterAtexit();   // register 0x004261a3

// 0x00426179
void __cdecl CLoadskinWnd_StaticInit() { CLoadskinWnd_DynamicInitializer(); CLoadskinWnd_RegisterAtexit(); }   // 0x004261a3; 0x00426183; 0x00426179

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CLoadskinWnd_InitSlot)() = CLoadskinWnd_StaticInit;   // 0x00426179; 0x005fb0cc (static-init table slot)
#pragma data_seg()
