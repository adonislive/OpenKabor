#include <string.h>  // strstr, wcsstr (the real C runtime header)
#include "CXStr.h"
// 0x00578370 CXStr::Find (Mac / PPC Find(const CXStr&, int&))
// Source shape: the pattern's length comes from the inline accessor Length() (0 for a null rep), as in 0x005776d0 CXStr::Insert;
// it gives the original's null test and length test (+0x38..+0x47), and this->length stays in EBX.
#include "Interlocked.h"


struct CXStrRep {
    int  refcount;  // 0x00
    int  alloc;     // 0x04
    int  length;    // 0x08
    int  encoding;  // 0x0c
    int  unk;       // 0x10
    char data[4];   // 0x14
};

struct CXStr_t_578370 {   // this function's own forms for the pattern / temporary
    CXStrRep* rep;
    int  Length() { return rep ? rep->length : 0; }
    CXStr_t_578370(const CXStr_t_578370& src) {      // copy ctor: AddRef, then assign (the original's order)
        if (src.rep) {
            int zero;
            int* volatile vp = (int*)src.rep;
            INTERLOCKED_INCREMENT(vp, zero);
        }
        rep = src.rep;
    }
    ~CXStr_t_578370() { if (rep) ((CXStr*)this)->FreeRep((int)rep);  rep = 0; } // 0x00575dc0
};

#pragma optimize("t", on)

bool CXStr::Find(const CXStr& searchPattern, int& foundPosition)   // 0x00578370
{
    CXStrRep* thisRep = (CXStrRep*)this->rep;
    if (thisRep == 0)
        return 0;
    if (thisRep->length <= 0)
        return 0;
    if (((CXStr_t_578370*)&searchPattern)->Length() > 0) {
        short* patData;
        if (thisRep->encoding == 0) {
            if (((CXStrRep*)searchPattern.rep)->encoding == 0) {
                char* found = strstr((char*)thisRep + 0x14,  // 0x005c7100
                                           (char*)searchPattern.rep + 0x14);
                if (found == 0)
                    return 0;
                foundPosition = (int)found - (int)this->rep - 0x14;
                return 1;
            }
            if (((CXStrRep*)searchPattern.rep)->encoding != 1)
                return 0;
            ((CXStr*)(((CXStr_t_578370*)this)))->Assure(thisRep->length + 1, 1);
            patData = (short*)((char*)searchPattern.rep + 0x14);
            thisRep = (CXStrRep*)this->rep;
            short* wA = ((short*)wcsstr((const wchar_t *)((short*)((char*)thisRep + 0x14)), (const wchar_t *)(patData)));  // 0x005cb73d
            if (wA == 0)
                return 0;
            foundPosition = ((int)wA - (int)this->rep - 0x14) >> 1;
            return 1;
        } else {
            if (thisRep->encoding != 1)
                return 0;
            if (((CXStrRep*)searchPattern.rep)->encoding == 0) {
                CXStr_t_578370 temp = *(CXStr_t_578370*)&searchPattern;
                ((CXStr*)&(temp))->Assure(temp.Length() + 1, 1);
                if (temp.rep == 0)
                    return 0;
                patData = (short*)((char*)temp.rep + 0x14);
                short* td = (short*)((char*)this->rep + 0x14);
                short* wfound = ((short*)wcsstr((const wchar_t *)(td), (const wchar_t *)(patData)));  // 0x005cb73d
                if (wfound == 0)
                    return 0;
                foundPosition = ((int)wfound - (int)this->rep - 0x14) >> 1;
                return 1;
            }
            if (((CXStrRep*)searchPattern.rep)->encoding != 1)
                return 0;
            patData = (short*)((char*)searchPattern.rep + 0x14);
        }

        short* wfound = ((short*)wcsstr((const wchar_t *)((short*)((char*)thisRep + 0x14)), (const wchar_t *)(patData)));  // 0x005cb73d
        if (wfound == 0)
            return 0;
        foundPosition = ((int)wfound - (int)this->rep - 0x14) >> 1;
        return 1;
    }
    return 0;
}

#pragma optimize("", on)
