// 0x00417745 static-init thunk of the CUITextureInfo object at 0x00630320: calls its init 0x0041774f, then jumps to its register
// function 0x0041776f (atexit of the destroy function 0x0041777b). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb078); one file per thunk in address order gives the table's order.
void __cdecl CContainerWnd_DynamicInitializer();   // init 0x0041774f
void __cdecl CContainerWnd_RegisterAtexit();   // register 0x0041776f

// 0x00417745
void __cdecl CContainerWnd_StaticInit() { CContainerWnd_DynamicInitializer(); CContainerWnd_RegisterAtexit(); }   // 0x0041776f; 0x0041774f; 0x00417745

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CContainerWnd_InitSlot)() = CContainerWnd_StaticInit;   // 0x00417745; 0x005fb078 (static-init table slot)
#pragma data_seg()
