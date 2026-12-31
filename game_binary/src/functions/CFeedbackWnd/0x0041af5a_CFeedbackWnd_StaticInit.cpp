// 0x0041af5a static-init thunk of the CUITextureInfo object at 0x006303e0: calls its init 0x0041af64, then jumps to its register
// function 0x0041af84 (atexit of the destroy function 0x0041af90). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb098); one file per thunk in address order gives the table's order.
void __cdecl CFeedbackWnd_DynamicInitializer();   // init 0x0041af64
void __cdecl CFeedbackWnd_RegisterAtexit();   // register 0x0041af84

// 0x0041af5a
void __cdecl CFeedbackWnd_StaticInit() { CFeedbackWnd_DynamicInitializer(); CFeedbackWnd_RegisterAtexit(); }   // 0x0041af84; 0x0041af64; 0x0041af5a

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CFeedbackWnd_InitSlot)() = CFeedbackWnd_StaticInit;   // 0x0041af5a; 0x005fb098 (static-init table slot)
#pragma data_seg()
