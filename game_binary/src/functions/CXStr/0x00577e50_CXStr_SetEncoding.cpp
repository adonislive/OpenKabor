// 0x00577e50 CXStr::SetEncoding (Mac / PPC SetEncoding(EStringEncoding))
#pragma optimize("t", on)
struct CXStrRep_0x00577e50 {
    int refcount;
    int alloc;
    int length;
    int encoding;
};
#include "CXStr.h"
void CXStr::SetEncoding(int encoding) {   // 0x00577e50
    if (rep == 0) {
        Assure(2, encoding);
    } else {
        Assure(((CXStrRep_0x00577e50*)rep)->length + 1, encoding);
    }
}
#pragma optimize("", on)
