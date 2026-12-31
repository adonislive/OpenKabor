#include <string.h>  // wcscmp (the real C runtime header)
#include "CXStr.h"
// 0x00576e70 CXStr::operator> (Mac / PPC operator>(const CXStr&) const)
// The same shape as 0x00576a70 CXStr::operator== (the wide branch's copy-constructed temporary)

#include "Interlocked.h"

extern "C" int __cdecl strcmp(const char*, const char*);
#pragma intrinsic(strcmp)

struct CXStr_t_576e70 {   // the temporaries in this function: copy without a null check, dtor without rep = 0
    int rep;
    CXStr_t_576e70(const CXStr_t_576e70& s)
    {
        int zero;
        int* volatile vp = (int*)s.rep;
        INTERLOCKED_INCREMENT(vp, zero);
        rep = s.rep;
    }
    ~CXStr_t_576e70()
    {
        if (rep)
            ((CXStr*)this)->FreeRep(rep); // 0x00575dc0
     rep = 0; }
};

#pragma optimize("t", on)

int CXStr::operator>(const CXStr& other) const   // 0x00576e70
{
    int* pRep = (int*)rep;
    if (pRep == 0)
        goto fail;

    if (other.rep == 0) {
        int e = pRep[3];
        if (e == 0)
            return *(char*)(pRep + 5) != 0;
        if (e == 1)
            return *(short*)(pRep + 5) != 0;
        goto fail;
    } else {
        int aEnc = pRep[3];
        if (aEnc == 0) {
            int bEnc = ((int*)other.rep)[3];
            if (bEnc == 0) {
                return strcmp((char*)(pRep + 5), (char*)((int*)other.rep + 5)) > 0;
            }
            if (bEnc != 1)
                goto fail;
            CXStr_t_576e70 temp(*(const CXStr_t_576e70*)this);
            ((CXStr*)(&temp))->SetEncoding(1); // 0x00577e50
            return wcscmp((unsigned short*)((int*)temp.rep + 5), (unsigned short*)((int*)other.rep + 5)) > 0;  // 0x005cb4be
        }
        if (aEnc != 1)
            goto fail;
        int bEnc = ((int*)other.rep)[3];
        if (bEnc == 1) {
            return wcscmp((unsigned short*)(pRep + 5), (unsigned short*)((int*)other.rep + 5)) > 0;  // 0x005cb4be
        }
        if (bEnc == 0) {
            CXStr_t_576e70 temp((const CXStr_t_576e70&)other);
            ((CXStr*)(&temp))->SetEncoding(1); // 0x00577e50
            return wcscmp((unsigned short*)((int*)rep + 5), (unsigned short*)((int*)temp.rep + 5)) > 0;  // 0x005cb4be
        }
    }
fail:
    return 0;
}

#pragma optimize("", on)
