// 0x0043b158 static-init thunk of the CUITextureInfo object at 0x00630e58: calls its init 0x0043b162, then jumps to its register
// function 0x0043b182 (atexit of the destroy function 0x0043b18e). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb134); one file per thunk in address order gives the table's order.
void __cdecl CTrainWnd_DynamicInitializer();   // init 0x0043b162
void __cdecl CTrainWnd_RegisterAtexit();   // register 0x0043b182

// 0x0043b158
void __cdecl CTrainWnd_StaticInit() { CTrainWnd_DynamicInitializer(); CTrainWnd_RegisterAtexit(); }   // 0x0043b182; 0x0043b162; 0x0043b158

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CTrainWnd_InitSlot)() = CTrainWnd_StaticInit;   // 0x0043b158; 0x005fb134 (static-init table slot)
#pragma data_seg()
