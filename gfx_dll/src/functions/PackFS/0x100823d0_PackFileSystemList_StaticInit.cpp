// The same code as eqgame 0x00564d40 (functions/PackFS/0x00564d40_PackFileSystemList_StaticInit.cpp).
// 0x100823d0 PackFileSystemList_StaticInit: runs when the DLL is loaded: empties _pfsList (0x100823e0) and has it given back when the DLL is
// unloaded (0x100823f0). The entry below is its place in the table of such functions (.CRT$XCU, 0x100da018); one file per entry in address
// order gives the table's order.
void __cdecl PackFileSystemList_DynamicInitializer();   // 0x100823e0
void __cdecl PackFileSystemList_RegisterAtexit();   // 0x100823f0

void __cdecl PackFileSystemList_StaticInit()   // 0x100823d0
{
    PackFileSystemList_DynamicInitializer();   // 0x100823e0
    PackFileSystemList_RegisterAtexit();   // 0x100823f0
}

#pragma data_seg(".CRT$XCU")
static void (__cdecl *PackFileSystemList_InitSlot)() = PackFileSystemList_StaticInit;   // 0x100823d0; 0x100da018
#pragma data_seg()
