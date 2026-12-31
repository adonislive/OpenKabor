// The same code as eqgame 0x00564da0 (functions/PackFS/0x00564da0_PackFileSystems_StaticInit.cpp).
// 0x10082430 PackFileSystems_StaticInit: runs when the DLL is loaded: makes _pfsMap (0x10082440) and has it destroyed when the DLL is
// unloaded (0x10082460). The entry below is its place in the table of such functions (.CRT$XCU, 0x100da01c); one file per entry in address
// order gives the table's order.
extern "C" void __cdecl PackFileSystems_DynamicInitializer();   // 0x10082440
void __cdecl PackFileSystems_RegisterAtexit();   // 0x10082460

void __cdecl PackFileSystems_StaticInit()   // 0x10082430
{
    PackFileSystems_DynamicInitializer();   // 0x10082440
    PackFileSystems_RegisterAtexit();   // 0x10082460
}

#pragma data_seg(".CRT$XCU")
static void (__cdecl *PackFileSystems_InitSlot)() = PackFileSystems_StaticInit;   // 0x10082430; 0x100da01c
#pragma data_seg()
