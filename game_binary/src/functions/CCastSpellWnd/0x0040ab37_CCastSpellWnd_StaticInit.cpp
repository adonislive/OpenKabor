// 0x0040ab37 static-init thunk of the CUITextureInfo object at 0x00630248: calls its init 0x0040ab41, then jumps to its register
// function 0x0040ab61 (atexit of the destroy function 0x0040ab6d). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb054); one file per thunk in address order gives the table's order.
void __cdecl CCastSpellWnd_DynamicInitializer();   // init 0x0040ab41
void __cdecl CCastSpellWnd_RegisterAtexit();   // register 0x0040ab61

// 0x0040ab37
void __cdecl CCastSpellWnd_StaticInit() { CCastSpellWnd_DynamicInitializer(); CCastSpellWnd_RegisterAtexit(); }   // 0x0040ab61; 0x0040ab41; 0x0040ab37

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CCastSpellWnd_InitSlot)() = CCastSpellWnd_StaticInit;   // 0x0040ab37; 0x005fb054 (static-init table slot)
#pragma data_seg()
