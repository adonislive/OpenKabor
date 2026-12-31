// 0x00404485 static-init thunk of CAlarmWnd_c_tiEmpty3, the CUITextureInfo object at 0x00630060: calls its init 0x0040448f, then jumps to its register
// function 0x004044af (atexit of the destroy function 0x004044bb). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb018); one file per thunk in address order gives the table's order.
void __cdecl CAlarmWnd_DynamicInitializer3();   // init 0x0040448f
void __cdecl CAlarmWnd_RegisterAtexit3();   // register 0x004044af

// 0x00404485
void __cdecl CAlarmWnd_StaticInit3() { CAlarmWnd_DynamicInitializer3(); CAlarmWnd_RegisterAtexit3(); }   // 0x004044af; 0x0040448f; 0x00404485

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CAlarmWnd_InitSlot3)() = CAlarmWnd_StaticInit3;   // 0x00404485; 0x005fb018 (static-init table slot)
#pragma data_seg()
