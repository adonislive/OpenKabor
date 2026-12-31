// The same code as eqgame 0x00564d50 (functions/PackFS/0x00564d50_PackFileSystemList_DynamicInitializer.cpp).
// 0x100823e0 PackFileSystemList_DynamicInitializer: the list of open pack files starts empty.
extern "C" int _pfsList;   // 0x10a4fab4
void __cdecl PackFileSystemList_DynamicInitializer(void) {   // 0x100823e0
    _pfsList = 0;   // 0x10a4fab4
}
