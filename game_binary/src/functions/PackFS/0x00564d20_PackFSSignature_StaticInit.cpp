#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)

// 0x00564d20 PackFSSignature_StaticInit

extern "C" void PackFSSignature_DynamicInitializer();   // 0x00564d30

void PackFSSignature_StaticInit()   // 0x00564d20
{
    PackFSSignature_DynamicInitializer();   // 0x00564d30; tail-call -> JMP under /O1
}

// 0x00564d20: this function is the static-init table entry at 0x005fb188 (.CRT$XCU); one file per entry in address order gives
// the table's order.
#pragma data_seg(".CRT$XCU")
static void (__cdecl *PackFSSignature_InitSlot)() = PackFSSignature_StaticInit;   // 0x00564d20; 0x005fb188 (static-init table slot)
#pragma data_seg()
