// 0x00433218 static-init thunk of the CUITextureInfo object at 0x00630698: calls its init 0x00433222, then jumps to its register
// function 0x00433242 (atexit of the destroy function 0x0043324e). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb10c); one file per thunk in address order gives the table's order.
void __cdecl CSocialEditWnd_DynamicInitializer();   // init 0x00433222
void __cdecl CSocialEditWnd_RegisterAtexit();   // register 0x00433242

// 0x00433218
void __cdecl CSocialEditWnd_StaticInit() { CSocialEditWnd_DynamicInitializer(); CSocialEditWnd_RegisterAtexit(); }   // 0x00433242; 0x00433222; 0x00433218

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CSocialEditWnd_InitSlot)() = CSocialEditWnd_StaticInit;   // 0x00433218; 0x005fb10c (static-init table slot)
#pragma data_seg()
