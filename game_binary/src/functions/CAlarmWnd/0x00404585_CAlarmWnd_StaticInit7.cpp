// 0x00404585 static-init thunk of CAlarmWnd_c_tiEmpty7, the CUITextureInfo object at 0x006300c0: calls its init 0x0040458f, then jumps to its register
// function 0x004045af (atexit of the destroy function 0x004045bb). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb028); one file per thunk in address order gives the table's order.
void __cdecl CAlarmWnd_DynamicInitializer7();   // init 0x0040458f
void __cdecl CAlarmWnd_RegisterAtexit7();   // register 0x004045af

// 0x00404585
void __cdecl CAlarmWnd_StaticInit7() { CAlarmWnd_DynamicInitializer7(); CAlarmWnd_RegisterAtexit7(); }   // 0x004045af; 0x0040458f; 0x00404585

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CAlarmWnd_InitSlot7)() = CAlarmWnd_StaticInit7;   // 0x00404585; 0x005fb028 (static-init table slot)
#pragma data_seg()
