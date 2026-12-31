// The same code as eqgame 0x00564d70 (functions/PackFS/0x00564d70_PackFileSystemList_AtexitDestructor.cpp).
// 0x10082400 PackFileSystemList_AtexitDestructor: _pfsList lets go of the first open pack file.
#include "ShareBase.h"

extern "C" ShareBase* _pfsList;   // 0x10a4fab4

extern "C" void PackFileSystemList_AtexitDestructor()   // 0x10082400
{
    if (_pfsList) {   // 0x10a4fab4
        ShareBase* victim = _pfsList;   // 0x10a4fab4
        _pfsList->refCount = _pfsList->refCount - 1;   // 0x10a4fab4
        if (victim->refCount == 0)
            delete victim;
    }
}
