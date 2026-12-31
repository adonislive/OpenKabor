// 0x0040225b static-init thunk of CAAWnd_c_tiEmpty, the CUITextureInfo object at 0x0062ffe8: calls its init 0x00402265, then jumps to its
// register function 0x004022e4 (atexit of the destroy function 0x004022f0). The table entry below is its slot in the
// static-init table (.CRT$XCU, eqgame 0x005fb004); one file per thunk in address order gives the table's order.
void __cdecl CAAWnd_DynamicInitializer();   // init 0x00402265
void __cdecl CAAWnd_RegisterAtexit();   // register 0x004022e4

// 0x0040225b
void __cdecl CAAWnd_StaticInit() { CAAWnd_DynamicInitializer(); CAAWnd_RegisterAtexit(); }   // 0x004022e4; 0x00402265; 0x0040225b

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CAAWnd_InitSlot)() = CAAWnd_StaticInit;   // 0x0040225b; 0x005fb004 (static-init table slot)
#pragma data_seg()
