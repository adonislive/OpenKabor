// The same code as eqgame 0x00564d20 (functions/PackFS/0x00564d20_PackFSSignature_StaticInit.cpp).
// 0x100823b0 PackFSSignature_StaticInit: sets _fourCC when the DLL is loaded.

extern "C" void PackFSSignature_DynamicInitializer();   // 0x100823c0

void PackFSSignature_StaticInit()   // 0x100823b0
{
    PackFSSignature_DynamicInitializer();   // 0x100823c0
}

// Its place in the table of the functions that run when the DLL is loaded (.CRT$XCU, 0x100da014); one file per entry in address order gives
// the table's order.
#pragma data_seg(".CRT$XCU")
static void (__cdecl *PackFSSignature_InitSlot)() = PackFSSignature_StaticInit;   // 0x100823b0; 0x100da014
#pragma data_seg()
