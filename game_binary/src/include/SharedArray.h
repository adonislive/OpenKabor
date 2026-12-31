// SharedArray.h -- SharedArray<T>::SharedT, the reference-counted array holder of the PackFS share templates (data
// close-out). Names from eqgame's own RTTI: type descriptor .?AUSharedT@?$SharedArray@U_PackFileKey@@@@ (base
// ShareBase; complete-object locator at 0x005e97bc, just before the vtable 0x005e97c0), so SharedT and _PackFileKey are
// structs. "new SharedT(aT, len )" (0x00608c78) is the allocation check that names the ctor's parameters.
// SharedArray<_PackFileKey>::SharedT: ctor 0x00567ee0, dtor 0x00567f20, scalar deleting dtor 0x00567f00 (slot 0).
// The member bodies are in those files (the source keeps one file per address); fields keep offset names.
#ifndef SHAREDARRAY_H
#define SHAREDARRAY_H

#include "ShareBase.h"

struct _PackFileKey;

template<class T> class SharedArray {
public:
    struct SharedT : public ShareBase {   // vtable 0x005e97c0 (T = _PackFileKey); vtable 0x005e9790 (T = char: eqgame RTTI .?AUSharedT@?$SharedArray@D@@; dtor 0x004d6a79; masked-bytes work)
        SharedT(T* aT, int len);           // 0x00567ee0 (T = _PackFileKey)
        virtual ~SharedT();                // 0x00567f20; slot 0 = the scalar deleting dtor 0x00567f00
        T*  field_08;                      // +0x08 (aT, the array)
        int field_0C;                      // +0x0C (len)
    };
};

#endif // SHAREDARRAY_H
