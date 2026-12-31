#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
extern int g_PackFSSignature; // 0x00809958

// 0x00564d30 PackFSSignature_DynamicInitializer - simple global copy
extern "C" void PackFSSignature_DynamicInitializer()   // 0x00564d30
{
    g_PackFSSignature = *(int*)"PFS ";   // 0x00809958; 0x00628ca8
}
