#include "CXStr.h"   // first, before any optimize pragma: CXStr's out-of-line ~CXStr / copy ctor take the binary's /Os forms (CXStr checklist item 15)

// 0x005c4bf0 CMemoryStream::GetString() (Mac, MMOBUGS EQClasses.h:2858): reads the length byte and that many characters into a new
// string (CXStr::CXStr(const char*, int) 0x00575fa0), moves past them and the NUL, and returns the string

#include "Interlocked.h"

#pragma optimize("t", on)

// Left on purpose: CXStrRep_0x005c4bf0 is the CXStr rep's layout (the reference count, the allocated size, the length, ...); the source has
// no class for the rep (CXStr.h keeps it as int rep), so this file declares the part it reads.
struct CXStrRep_0x005c4bf0 {
    int refcount;   // [0]
    int alloc;      // [4]
    int length;     // [8]
    int encoding;   // [12]
    int unknown;    // [16]
    char data[4];   // [20]
};


#include "CMemoryStream.h"

CXStr CMemoryStream::GetString() {   // 0x005c4bf0
    char len = *Cursor;
    Cursor++;
    CXStr result(Cursor, len);   // 0x00575fa0
    int strLen = result.rep ? ((CXStrRep_0x005c4bf0*)result.rep)->length : 0;
    Cursor += strLen + 1;
    return result;
}
