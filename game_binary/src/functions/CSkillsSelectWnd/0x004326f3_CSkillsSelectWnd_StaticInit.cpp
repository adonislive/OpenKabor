// 0x004326f3 static-init thunk of CSkillsSelectWnd_c_tiEmpty, the CUITextureInfo object at 0x00630668: calls its init 0x004326fd, then jumps to its register
// function 0x0043271d (atexit of the destroy function 0x00432729). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb104); one file per thunk in address order gives the table's order.
void __cdecl CSkillsSelectWnd_DynamicInitializer();   // init 0x004326fd
void __cdecl CSkillsSelectWnd_RegisterAtexit();   // register 0x0043271d

// 0x004326f3
void __cdecl CSkillsSelectWnd_StaticInit() { CSkillsSelectWnd_DynamicInitializer(); CSkillsSelectWnd_RegisterAtexit(); }   // 0x0043271d; 0x004326fd; 0x004326f3

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CSkillsSelectWnd_InitSlot)() = CSkillsSelectWnd_StaticInit;   // 0x004326f3; 0x005fb104 (static-init table slot)
#pragma data_seg()
