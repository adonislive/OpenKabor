// 0x00404505 static-init thunk of CAlarmWnd_c_tiEmpty5, the CUITextureInfo object at 0x00630090: calls its init 0x0040450f, then jumps to its register
// function 0x0040452f (atexit of the destroy function 0x0040453b). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb020); one file per thunk in address order gives the table's order.
void __cdecl CAlarmWnd_DynamicInitializer5();   // init 0x0040450f
void __cdecl CAlarmWnd_RegisterAtexit5();   // register 0x0040452f

// 0x00404505
void __cdecl CAlarmWnd_StaticInit5() { CAlarmWnd_DynamicInitializer5(); CAlarmWnd_RegisterAtexit5(); }   // 0x0040452f; 0x0040450f; 0x00404505

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CAlarmWnd_InitSlot5)() = CAlarmWnd_StaticInit5;   // 0x00404505; 0x005fb020 (static-init table slot)
#pragma data_seg()
