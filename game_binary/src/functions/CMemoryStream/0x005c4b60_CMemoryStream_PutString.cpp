// 0x005c4b60 CMemoryStream::PutString(CXStr&) (Mac, MMOBUGS EQClasses.h:2861): writes the string as its length byte, its characters
// and the NUL (cut to 0xFF characters first, CXStr::CopySelf 0x00577ba0; the text through CXStr::operator char* 0x00577e80); an empty
// string writes two 0 bytes

#pragma optimize("t", on)

extern "C" void* __cdecl memcpy(void*, const void*, unsigned int);
#pragma intrinsic(memcpy)

#include "CXStr.h"
#include "CMemoryStream.h"
// Left on purpose: CXStrRep_wstb is the CXStr rep's layout (the reference count, the allocated size, the length, ...); the source has
// no class for the rep (CXStr.h keeps it as int rep), so this file declares the part it reads.
struct CXStrRep_wstb { int refcount; int alloc; int length; };



void CMemoryStream::PutString(CXStr& s) {   // 0x005c4b60
    if (s.rep) {
        // Left on purpose (measured): the length read through the cast on the next line; read plainly the
        // function keeps its size (0x90) but its bytes differ.
        int v = *(volatile int*)&((CXStrRep_wstb*)s.rep)->length;
        if (v > 0xff) {
            s.CopySelf(0, 0xff);   // 0x00577ba0
        }
    }
    int len;
    if (s.rep) {
        len = ((CXStrRep_wstb*)s.rep)->length;
    } else {
        len = 0;
    }
    *Cursor = len;
    Cursor++;
    if (len == 0) {
        *Cursor = len;
        Cursor++;
        return;
    }
    int copySize = len + 1;
    char* src = s;   // CXStr::operator char* 0x00577e80
    memcpy(Cursor, src, copySize);
    Cursor += copySize;
}
