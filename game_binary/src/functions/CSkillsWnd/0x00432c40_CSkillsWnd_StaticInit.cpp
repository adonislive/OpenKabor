// 0x00432c40 static-init thunk of the CUITextureInfo object at 0x00630680: calls its init 0x00432c4a, then jumps to its register
// function 0x00432c6a (atexit of the destroy function 0x00432c76). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb108); one file per thunk in address order gives the table's order.
void __cdecl CSkillsWnd_DynamicInitializer();   // init 0x00432c4a
void __cdecl CSkillsWnd_RegisterAtexit();   // register 0x00432c6a

// 0x00432c40
void __cdecl CSkillsWnd_StaticInit() { CSkillsWnd_DynamicInitializer(); CSkillsWnd_RegisterAtexit(); }   // 0x00432c6a; 0x00432c4a; 0x00432c40

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CSkillsWnd_InitSlot)() = CSkillsWnd_StaticInit;   // 0x00432c40; 0x005fb108 (static-init table slot)
#pragma data_seg()
