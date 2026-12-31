// 0x004045c5 static-init thunk of CAlarmWnd_c_tiEmpty8, the CUITextureInfo object at 0x006300d8: calls its init 0x004045cf, then jumps to its register
// function 0x004045ef (atexit of the destroy function 0x004045fb). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb02c); one file per thunk in address order gives the table's order.
void __cdecl CAlarmWnd_DynamicInitializer8();   // init 0x004045cf
void __cdecl CAlarmWnd_RegisterAtexit8();   // register 0x004045ef

// 0x004045c5
void __cdecl CAlarmWnd_StaticInit8() { CAlarmWnd_DynamicInitializer8(); CAlarmWnd_RegisterAtexit8(); }   // 0x004045ef; 0x004045cf; 0x004045c5

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CAlarmWnd_InitSlot8)() = CAlarmWnd_StaticInit8;   // 0x004045c5; 0x005fb02c (static-init table slot)
#pragma data_seg()
