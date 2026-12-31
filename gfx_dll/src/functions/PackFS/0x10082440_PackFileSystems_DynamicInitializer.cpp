// The same code as eqgame 0x00564db0 (functions/PackFS/0x00564db0_PackFileSystems_DynamicInitializer.cpp).
// 0x10082440 PackFileSystems_DynamicInitializer: makes _pfsMap, the map of open pack files, an empty map.
#include "PackFSTree.h"

extern "C" void PackFileSystems_DynamicInitializer()   // 0x10082440
{
    char allocator, keyCompare;
    _pfsMap.constructMap(&keyCompare, &allocator);   // 0x10a4faa0; 0x10083350
}
