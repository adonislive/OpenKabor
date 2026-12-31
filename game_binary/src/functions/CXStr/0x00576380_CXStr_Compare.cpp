#include <string.h>  // strcoll, wcscmp, wcscoll (the real C runtime header)
#include "CXStr.h"
// 0x00576380 CXStr::Compare (Mac / PPC Compare(const CXStr&, CompareCode) const)
#include "Interlocked.h"

extern "C" int __cdecl strcmp(const char* a, const char* b);

#pragma intrinsic(strcmp)

#pragma optimize("t", on)


// copies of *other -- guard RETAINED
#pragma optimize("", on)   // (placement): CXStr_t_576380 in the default state, so its dtor's copy is the binary's /Os form (0x00402247)
struct CXStr_t_576380 {   // this function's own forms for its temporaries
    int rep;

    CXStr_t_576380() : rep(0) {}
    CXStr_t_576380(const CXStr_t_576380& source) {
        int d = source.rep;
        if (d) {
            int zero;
            int* volatile vp = (int*)d;
            INTERLOCKED_INCREMENT(vp, zero);
        }
        rep = source.rep;
    }
    ~CXStr_t_576380() {
        if (rep) {
            ((CXStr*)this)->FreeRep(rep); // 0x00575dc0
        }
        rep = 0;
    }
};
#pragma optimize("t", on)   // back on after it

// copies of *this -- guard ELIDED

#pragma optimize("", on)   // (placement): CXStrT in the default state, so its dtor's copy is the binary's /Os form (0x00402247)
struct CXStrT {
    int rep;
    CXStrT(const CXStr_t_576380& source) {
        int zero;
        int* volatile vp = (int*)source.rep;
        INTERLOCKED_INCREMENT(vp, zero);
        rep = source.rep;
    }
    ~CXStrT() {
        if (rep) {
            ((CXStr*)this)->FreeRep(rep); // 0x00575dc0
        }
        rep = 0;
    }
};
#pragma optimize("t", on)   // back on after it

__inline int cmpLowerN(CXStr_t_576380& a, CXStrT& b) {
    ((CXStr*)(&a))->SetLowerCase();
    ((CXStr*)(&b))->SetLowerCase();
    return wcscmp((unsigned short*)((int*)a.rep + 5), (unsigned short*)((int*)b.rep + 5));  // 0x005cb4be
}

__inline int cmpLowerW(CXStrT& a, CXStr_t_576380& b) {
    ((CXStr*)(&a))->SetLowerCase();
    ((CXStr*)(&b))->SetLowerCase();
    return wcscmp((unsigned short*)((int*)a.rep + 5), (unsigned short*)((int*)b.rep + 5));  // 0x005cb4be
}

extern "C" void g_ctx_pad_CXStr_Compare(void) { }   // 0x00576380; the same original pad, named per file (as 0x00579dc0's g_ctx_pad_sit): one shared name _g_ctx_pad would be defined in 32 objects (a link duplicate)
// 0x00576380
int CXStr::Compare(const CXStr& other, int mode) const {   // 0x00576380 (PPC Compare(const CXStr&, ...): the parameter is a reference now, same bytes)
    if (this->rep == 0) {
        int r = other.rep;
        if (r != 0) {
            if (((int*)r)[3] == 0)
                return (*(char*)((int*)r + 5) != 0) ? -1 : 0;
            return (*(unsigned short*)((int*)r + 5) != 0) ? -1 : 0;
        }
        return 0;
    }
    if (other.rep == 0) {
        if (((int*)this->rep)[3] == 0)
            return (int)*(char*)((int*)this->rep + 5);
        return (unsigned)*(unsigned short*)((int*)this->rep + 5);
    }
    if (((int*)this->rep)[3] == 0) {
        if (((int*)other.rep)[3] == 0) {
            switch (mode) {
            case 0:
                return strcmp((char*)((int*)this->rep + 5), (char*)((int*)other.rep + 5));
            case 1: {
                CXStrT a(*(CXStr_t_576380*)this);
                CXStr_t_576380 b(*(CXStr_t_576380*)&other);
                ((CXStr*)(&a))->SetLowerCase();
                ((CXStr*)(&b))->SetLowerCase();
                return strcmp((char*)((int*)a.rep + 5), (char*)((int*)b.rep + 5));
            }
            case 2:
                return strcoll((const char *)((unsigned char*)((int*)this->rep + 5)), (const char *)((unsigned char*)((int*)other.rep + 5)));  // 0x005cb5c2
            }
        }
        else if (((int*)other.rep)[3] == 1) {
            CXStrT a(*(CXStr_t_576380*)this);
            ((CXStr*)(&a))->SetEncoding(1); // 0x00577e50
            switch (mode) {
            case 0: {
                int r0 = wcscmp((unsigned short*)((int*)a.rep + 5), (unsigned short*)((int*)other.rep + 5));  // 0x005cb4be
                return r0;
            }
            case 1:
                return cmpLowerW(a, CXStr_t_576380(*(CXStr_t_576380*)&other));
            case 2: {
                int r2 = wcscoll((const wchar_t *)((char*)((int*)a.rep + 5)), (const wchar_t *)((char*)((int*)other.rep + 5)));  // 0x005cb4f3
                return r2;
            }
            }
            return 0;
        }
    }
    else if (((int*)this->rep)[3] == 1) {
        if (((int*)other.rep)[3] == 0) {
            CXStrT b(*(CXStr_t_576380*)&other);
            ((CXStr*)(&b))->SetEncoding(1); // 0x00577e50
            switch (mode) {
            case 0: {
                int r0 = wcscmp((unsigned short*)((int*)this->rep + 5), (unsigned short*)((int*)b.rep + 5));  // 0x005cb4be
                return r0;
            }
            case 1:
                return cmpLowerN(CXStr_t_576380(*(CXStr_t_576380*)this), b);
            case 2: {
                int r2 = wcscoll((const wchar_t *)((char*)((int*)this->rep + 5)), (const wchar_t *)((char*)((int*)b.rep + 5)));  // 0x005cb4f3
                return r2;
            }
            }
            return 0;
        }
        else if (((int*)other.rep)[3] == 1) {
            switch (mode) {
            case 0:
                return wcscmp((unsigned short*)((int*)this->rep + 5), (unsigned short*)((int*)other.rep + 5));  // 0x005cb4be
            case 1: {
                CXStrT a(*(CXStr_t_576380*)this);
                CXStr_t_576380 b(*(CXStr_t_576380*)&other);
                ((CXStr*)(&a))->SetLowerCase();
                ((CXStr*)(&b))->SetLowerCase();
                return wcscmp((unsigned short*)((int*)a.rep + 5), (unsigned short*)((int*)b.rep + 5));  // 0x005cb4be
            }
            case 2:
                return wcscoll((const wchar_t *)((char*)((int*)this->rep + 5)), (const wchar_t *)((char*)((int*)other.rep + 5)));  // 0x005cb4f3
            }
        }
    }
    return 0;
}
