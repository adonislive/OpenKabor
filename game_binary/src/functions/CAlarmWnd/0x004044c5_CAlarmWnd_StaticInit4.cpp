// 0x004044c5 static-init thunk of CAlarmWnd_c_tiEmpty4, the CUITextureInfo object at 0x00630078: calls its init 0x004044cf, then jumps to its register
// function 0x004044ef (atexit of the destroy function 0x004044fb). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb01c); one file per thunk in address order gives the table's order.
void __cdecl CAlarmWnd_DynamicInitializer4();   // init 0x004044cf
void __cdecl CAlarmWnd_RegisterAtexit4();   // register 0x004044ef

// 0x004044c5
void __cdecl CAlarmWnd_StaticInit4() { CAlarmWnd_DynamicInitializer4(); CAlarmWnd_RegisterAtexit4(); }   // 0x004044ef; 0x004044cf; 0x004044c5

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CAlarmWnd_InitSlot4)() = CAlarmWnd_StaticInit4;   // 0x004044c5; 0x005fb01c (static-init table slot)
#pragma data_seg()
