// The same code as eqgame 0x00567cb0 (functions/SharedPointer/0x00567cb0_getObjectDataPointer.cpp).
// 0x100851a0 Share<_PackFSData>::operator->: the pack file it stands for; the body is in Share.h. A file name can't have the > in it.
#include "_PackFSData.h"

inline _PackFSData* PackFSDataShare::operator->() const { return shared->object; }   // Share's body

// The pointers make the compiler write them out; the linker drops the pointers and folds the two into one.
__declspec(selectany) _PackFSData* (Share<_PackFSData>::*g_writeOut_Share_arrow)() const = &Share<_PackFSData>::operator->;
__declspec(selectany) _PackFSData* (PackFSDataShare::*g_writeOut_PackFSDataShare_arrow)() const = &PackFSDataShare::operator->;
