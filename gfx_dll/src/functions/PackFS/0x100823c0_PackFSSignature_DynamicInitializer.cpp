// The same code as eqgame 0x00564d30 (functions/PackFS/0x00564d30_PackFSSignature_DynamicInitializer.cpp).
extern int _fourCC; // 0x10a4fab0

// 0x100823c0 PackFSSignature_DynamicInitializer: sets _fourCC, the mark of a pack file, to "PFS ".
extern "C" void PackFSSignature_DynamicInitializer()   // 0x100823c0
{
    _fourCC = *(int*)"PFS ";   // 0x10a4fab0; 0x100f99dc
}
