// 0x0040975c static-init thunk of the CUITextureInfo object at 0x00630200: calls its init 0x00409766, then jumps to its register
// function 0x00409786 (atexit of the destroy function 0x00409792). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb048); one file per thunk in address order gives the table's order.
void __cdecl CBuffWindow_DynamicInitializer();   // init 0x00409766
void __cdecl CBuffWindow_RegisterAtexit();   // register 0x00409786

// 0x0040975c
void __cdecl CBuffWindow_StaticInit() { CBuffWindow_DynamicInitializer(); CBuffWindow_RegisterAtexit(); }   // 0x00409786; 0x00409766; 0x0040975c

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CBuffWindow_InitSlot)() = CBuffWindow_StaticInit;   // 0x0040975c; 0x005fb048 (static-init table slot)
#pragma data_seg()
