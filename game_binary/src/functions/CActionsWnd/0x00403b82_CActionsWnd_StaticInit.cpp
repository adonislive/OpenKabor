// 0x00403b82 static-init thunk of the CUITextureInfo object at 0x00630000: calls its init 0x00403b8c, then jumps to its register
// function 0x00403bac (atexit of the destroy function 0x00403bb8). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb008); one file per thunk in address order gives the table's order.
void __cdecl CActionsWnd_DynamicInitializer();   // init 0x00403b8c
void __cdecl CActionsWnd_RegisterAtexit();   // register 0x00403bac

// 0x00403b82
void __cdecl CActionsWnd_StaticInit() { CActionsWnd_DynamicInitializer(); CActionsWnd_RegisterAtexit(); }   // 0x00403bac; 0x00403b8c; 0x00403b82

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CActionsWnd_InitSlot)() = CActionsWnd_StaticInit;   // 0x00403b82; 0x005fb008 (static-init table slot)
#pragma data_seg()
