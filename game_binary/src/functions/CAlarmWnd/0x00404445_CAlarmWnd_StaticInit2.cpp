// 0x00404445 static-init thunk of CAlarmWnd_c_tiEmpty2, the CUITextureInfo object at 0x00630048: calls its init 0x0040444f, then jumps to its register
// function 0x0040446f (atexit of the destroy function 0x0040447b). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb014); one file per thunk in address order gives the table's order.
void __cdecl CAlarmWnd_DynamicInitializer2();   // init 0x0040444f
void __cdecl CAlarmWnd_RegisterAtexit2();   // register 0x0040446f

// 0x00404445
void __cdecl CAlarmWnd_StaticInit2() { CAlarmWnd_DynamicInitializer2(); CAlarmWnd_RegisterAtexit2(); }   // 0x0040446f; 0x0040444f; 0x00404445

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CAlarmWnd_InitSlot2)() = CAlarmWnd_StaticInit2;   // 0x00404445; 0x005fb014 (static-init table slot)
#pragma data_seg()
