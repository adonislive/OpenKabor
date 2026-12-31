// 0x00575a40 CXStr::AssureCopy (MMOBugs EQClasses.h AssureCopy(); no Mac / PPC symbol -- inline there)
#include "CXStr.h"
#pragma optimize("t", on)
struct CXStrRep_0x00575a40 {
    int refcount;
    int alloc;
    int length;
    int encoding;
};
struct stub_0x00575a40 {   // this function's view of CXStr: the rep typed
    CXStrRep_0x00575a40* rep;
};
// 0x00575a40
void CXStr::AssureCopy() {
    if (((stub_0x00575a40*)this)->rep) {
        Assure(((stub_0x00575a40*)this)->rep->length + 1, ((stub_0x00575a40*)this)->rep->encoding);
    }
}
#pragma optimize("", on)
