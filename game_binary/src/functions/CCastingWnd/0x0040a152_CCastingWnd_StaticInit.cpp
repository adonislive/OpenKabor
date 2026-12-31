// 0x0040a152 static-init thunk of the CUITextureInfo object at 0x00630230: calls its init 0x0040a15c, then jumps to its register
// function 0x0040a17c (atexit of the destroy function 0x0040a188). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb050); one file per thunk in address order gives the table's order.
void __cdecl CCastingWnd_DynamicInitializer();   // init 0x0040a15c
void __cdecl CCastingWnd_RegisterAtexit();   // register 0x0040a17c

// 0x0040a152
void __cdecl CCastingWnd_StaticInit() { CCastingWnd_DynamicInitializer(); CCastingWnd_RegisterAtexit(); }   // 0x0040a17c; 0x0040a15c; 0x0040a152

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CCastingWnd_InitSlot)() = CCastingWnd_StaticInit;   // 0x0040a152; 0x005fb050 (static-init table slot)
#pragma data_seg()
