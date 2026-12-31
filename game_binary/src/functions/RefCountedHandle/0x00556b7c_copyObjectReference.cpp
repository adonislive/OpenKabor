#include "EQMisc.h"

// 0x00556b7c copyObjectReference
struct Creator { int field_0; int field_4; Creator(const Creator& src); };   // the ref-counted value class (BitArray family)
// 0x00556b7c
Creator::Creator(const Creator& src) {   // the copy ctor (was CopyObjRef_t(CopyObjRef_src*))
    field_4 = src.field_4;
    field_0 = src.field_0;
    ((int*)field_0)[3]++;
}
