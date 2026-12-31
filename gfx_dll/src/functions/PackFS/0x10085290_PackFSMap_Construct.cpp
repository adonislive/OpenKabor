// The same code as eqgame 0x00567d60 (functions/SharedPointer/0x00567d60_copyKeyAndAddRef.cpp).
// 0x10085290 PackFSMap_Construct: std::_Construct, a copy of a key and value (the VC6 library; copyKeyAndAddRef here before), for
// _pfsMap, the map of open pack files.
// The value is a shared pointer, so what it stands for gets one user more.
#include "ShareBase.h"

extern "C" void __cdecl PackFSMap_Construct(int* dest, int* src)   // 0x10085290
{
    if (dest != 0) {
        dest[0] = src[0];   // the key
        ShareBase* holder = (ShareBase*)src[1];
        dest[1] = (int)holder;
        if (holder != 0) {
            holder->refCount++;
        }
    }
}
