// 0x10085270 Share<_PackFSData>::~Share: gives the shared object up; the body is in Share.h.
// The other holders' destructors (Share<> of the other types, SharedArray<char>, SharedString, FilePath, ...) have the same code; the
// linker kept one copy.
// COMPILE_FLAGS: /O2
#include "_PackFSData.h"

inline PackFSDataShare::~PackFSDataShare() { if (shared) shared->decrementReferenceCount(); }   // Share's body

// Inline: the linker never merges an ordinary function with an inline one of the same code. The pointers make the compiler write them
// out; the linker drops the pointers and folds the two into one.
#pragma inline_depth(0)
inline void writeOut_Share_destructor(Share<_PackFSData>* object)
{
    object->Share<_PackFSData>::~Share();
}
inline void writeOut_PackFSDataShare_destructor(PackFSDataShare* object)
{
    object->PackFSDataShare::~PackFSDataShare();
}
#pragma inline_depth()
__declspec(selectany) void (*g_writeOut_Share_destructor)(Share<_PackFSData>*) = writeOut_Share_destructor;
__declspec(selectany) void (*g_writeOut_PackFSDataShare_destructor)(PackFSDataShare*) = writeOut_PackFSDataShare_destructor;
