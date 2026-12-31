// 0x00416305 static-init thunk of the CUITextureInfo object at 0x006302f0: calls its init 0x0041630f, then jumps to its register
// function 0x0041632f (atexit of the destroy function 0x0041633b). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb070); one file per thunk in address order gives the table's order.
void __cdecl CConfirmationDialog_DynamicInitializer();   // init 0x0041630f
void __cdecl CConfirmationDialog_RegisterAtexit();   // register 0x0041632f

// 0x00416305
void __cdecl CConfirmationDialog_StaticInit() { CConfirmationDialog_DynamicInitializer(); CConfirmationDialog_RegisterAtexit(); }   // 0x0041632f; 0x0041630f; 0x00416305

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CConfirmationDialog_InitSlot)() = CConfirmationDialog_StaticInit;   // 0x00416305; 0x005fb070 (static-init table slot)
#pragma data_seg()
