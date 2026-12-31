// 0x00404545 static-init thunk of CAlarmWnd_c_tiEmpty6, the CUITextureInfo object at 0x006300a8: calls its init 0x0040454f, then jumps to its register
// function 0x0040456f (atexit of the destroy function 0x0040457b). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb024); one file per thunk in address order gives the table's order.
void __cdecl CAlarmWnd_DynamicInitializer6();   // init 0x0040454f
void __cdecl CAlarmWnd_RegisterAtexit6();   // register 0x0040456f

// 0x00404545
void __cdecl CAlarmWnd_StaticInit6() { CAlarmWnd_DynamicInitializer6(); CAlarmWnd_RegisterAtexit6(); }   // 0x0040456f; 0x0040454f; 0x00404545

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CAlarmWnd_InitSlot6)() = CAlarmWnd_StaticInit6;   // 0x00404545; 0x005fb024 (static-init table slot)
#pragma data_seg()
