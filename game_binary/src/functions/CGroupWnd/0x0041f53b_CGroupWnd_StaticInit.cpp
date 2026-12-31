// 0x0041f53b static-init thunk of the CUITextureInfo object at 0x00630458: calls its init 0x0041f545, then jumps to its register
// function 0x0041f565 (atexit of the destroy function 0x0041f571). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb0ac); one file per thunk in address order gives the table's order.
void __cdecl CGroupWnd_DynamicInitializer();   // init 0x0041f545
void __cdecl CGroupWnd_RegisterAtexit();   // register 0x0041f565

// 0x0041f53b
void __cdecl CGroupWnd_StaticInit() { CGroupWnd_DynamicInitializer(); CGroupWnd_RegisterAtexit(); }   // 0x0041f565; 0x0041f545; 0x0041f53b

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CGroupWnd_InitSlot)() = CGroupWnd_StaticInit;   // 0x0041f53b; 0x005fb0ac (static-init table slot)
#pragma data_seg()
