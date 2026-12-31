// 0x004340ee static-init thunk of the CUITextureInfo object at 0x006306b0: calls its init 0x004340f8, then jumps to its register
// function 0x00434118 (atexit of the destroy function 0x00434124). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb110); one file per thunk in address order gives the table's order.
void __cdecl CSoulmarkWnd_DynamicInitializer();   // init 0x004340f8
void __cdecl CSoulmarkWnd_RegisterAtexit();   // register 0x00434118

// 0x004340ee
void __cdecl CSoulmarkWnd_StaticInit() { CSoulmarkWnd_DynamicInitializer(); CSoulmarkWnd_RegisterAtexit(); }   // 0x00434118; 0x004340f8; 0x004340ee

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CSoulmarkWnd_InitSlot)() = CSoulmarkWnd_StaticInit;   // 0x004340ee; 0x005fb110 (static-init table slot)
#pragma data_seg()
