// 0x004285a3 static-init thunk of the CUITextureInfo object at 0x00630548: calls its init 0x004285ad, then jumps to its register
// function 0x004285cd (atexit of the destroy function 0x004285d9). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb0d4); one file per thunk in address order gives the table's order.
void __cdecl CMerchantWnd_DynamicInitializer();   // init 0x004285ad
void __cdecl CMerchantWnd_RegisterAtexit();   // register 0x004285cd

// 0x004285a3
void __cdecl CMerchantWnd_StaticInit() { CMerchantWnd_DynamicInitializer(); CMerchantWnd_RegisterAtexit(); }   // 0x004285cd; 0x004285ad; 0x004285a3

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CMerchantWnd_InitSlot)() = CMerchantWnd_StaticInit;   // 0x004285a3; 0x005fb0d4 (static-init table slot)
#pragma data_seg()
