// COMPILE_FLAGS: /O1 /GR
// Not EqMobileEmitter's: the pack-file data / ShareBase code below.

// 0x004d6a79 _PackFSData_~PackFSData
// data close-out: the base is the header class ShareBase (was the local RefCountBase_pfs, whose
// dtor no file defined, plus the hand store of g_0x005e97a8). The compiler expands ShareBase's inline dtor -- it stores
// ??_7ShareBase@@6B@ (0x005e97a8) and calls the out-of-line copy of ShareBase's inline decrementReferenceCount
// (0x004d56cf, a compiler_generated.txt fold line) -- and emits ShareBase's out-of-line dtor for the unwind funclet
// (0x004d6abb, a compiler_generated.txt line). Both with this file as producer.

// the class is SharedArray<char>::SharedT -- eqgame RTTI .?AUSharedT@?$SharedArray@D@@ at its
// vtable 0x005e9790 (SharedArray.h, base ShareBase) -- was the local stand-in PackFSData_dtor_t : ShareBase { void* f08; }
#include "SharedArray.h"

template<>
SharedArray<char>::SharedT::~SharedT()   // 0x004d6a79
{
    ::operator delete(field_08);
}
