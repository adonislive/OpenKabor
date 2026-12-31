#pragma optimize("t", on)   // eqgame compiled this static-init thunk /Ot (16-byte aligned, 0x90-padded: its initializer starts at +16)
// 0x00580d80 static-init thunk of CScreenPieceTemplate_c_tiEmpty, the CUITextureInfo object at 0x00809ce8: calls its init 0x00580d90, then jumps to its register
// function 0x00580db0 (atexit of the destroy function 0x00580dc0). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb1b4); one file per thunk in address order gives the table's order.
void __cdecl CScreenPieceTemplate_DynamicInitializer();   // init 0x00580d90
void __cdecl CScreenPieceTemplate_RegisterAtexit();   // register 0x00580db0

// 0x00580d80
void __cdecl CScreenPieceTemplate_StaticInit() { CScreenPieceTemplate_DynamicInitializer(); CScreenPieceTemplate_RegisterAtexit(); }   // 0x00580db0; 0x00580d90; 0x00580d80

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CScreenPieceTemplate_InitSlot)() = CScreenPieceTemplate_StaticInit;   // 0x00580d80; 0x005fb1b4 (static-init table slot)
#pragma data_seg()
