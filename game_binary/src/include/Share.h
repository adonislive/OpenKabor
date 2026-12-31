// Share.h -- Share<T>, the PackFS reference-counted handle template, and its nested SharedT (
//). Names from eqgame's own RTTI (type descriptors, read through the vtables' complete-object locators):
//   vtable 0x005e97b0: .?AUSharedT@?$Share@V?$map@KU_PackFileKey@@U?$less@K@std@@V?$allocator@U_PackFileKey@@@3@@std@@@@
//   vtable 0x005e97b8: .?AUSharedT@?$Share@U_PackFSData@@@@
// both with base ShareBase. So SharedT, _PackFSData and _PackFileKey are structs, std::map and std::allocator classes,
// std::less a struct (VC6 <map> / <functional> / <xmemory>); declared here as library_names.h declares std::_Lockit,
// not from those headers. "new SharedT(pNewT )" (0x00628d1c) is the allocation check that names the ctor's parameter.
// The member bodies are in the address files (one file per address); fields keep offset names.
#ifndef SHARE_H
#define SHARE_H

#include "ShareBase.h"

namespace std {
template<class _Ty> struct less;
template<class _Ty> class allocator;
template<class _K, class _Ty, class _Pr, class _A> class map;
}
struct _PackFileKey;
struct _PackFSData;

template<class T> class Share {
public:
    struct SharedT : public ShareBase {   // vtable 0x005e97b0 (T = std::map<unsigned long, _PackFileKey, ...>); 0x005e97b8 (T = _PackFSData)
        SharedT(T* pNewT);                // 0x00567db0 (T = _PackFSData)
        virtual ~SharedT();               // 0x00567420 (T = std::map<...>); 0x00567df0 (T = _PackFSData)
        T* field_08;                      // +0x08 (pNewT, the shared object)
    };
};

#endif // SHARE_H
