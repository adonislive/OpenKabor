// 0x00403fdc static-init thunk of the CUITextureInfo object at 0x00630018: calls its init 0x00403fe6, then jumps to its register
// function 0x00404006 (atexit of the destroy function 0x00404012). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb00c); one file per thunk in address order gives the table's order.
void __cdecl CAlarmWnd_DynamicInitializer();   // init 0x00403fe6
void __cdecl CAlarmWnd_RegisterAtexit();   // register 0x00404006

// 0x00403fdc
void __cdecl CAlarmWnd_StaticInit() { CAlarmWnd_DynamicInitializer(); CAlarmWnd_RegisterAtexit(); }   // 0x00404006; 0x00403fe6; 0x00403fdc

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CAlarmWnd_InitSlot)() = CAlarmWnd_StaticInit;   // 0x00403fdc; 0x005fb00c (static-init table slot)
#pragma data_seg()
