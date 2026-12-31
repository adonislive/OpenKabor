// 0x0043779b static-init thunk of the CUITextureInfo object at 0x00630de0: calls its init 0x004377a5, then jumps to its register
// function 0x004377c5 (atexit of the destroy function 0x004377d1). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb120); one file per thunk in address order gives the table's order.
void __cdecl CTargetWnd_DynamicInitializer();   // init 0x004377a5
void __cdecl CTargetWnd_RegisterAtexit();   // register 0x004377c5

// 0x0043779b
void __cdecl CTargetWnd_StaticInit() { CTargetWnd_DynamicInitializer(); CTargetWnd_RegisterAtexit(); }   // 0x004377c5; 0x004377a5; 0x0043779b

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CTargetWnd_InitSlot)() = CTargetWnd_StaticInit;   // 0x0043779b; 0x005fb120 (static-init table slot)
#pragma data_seg()
