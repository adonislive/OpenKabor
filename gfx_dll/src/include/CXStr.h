/* CXStr.h -- the string class, the same as eqgame's (src/include/CXStr.h): most
   of its functions here have eqgame's instructions. The names of the class and its functions are eqgame's; the types come from the Mac
   and PPC symbols. The names of CStrRep's and CXStrCacheEntry's fields are ours; MMOBUGS has Length and Encoding for two of them. */
#ifndef CXSTR_H
#define CXSTR_H
#include <stddef.h>
#include "Interlocked.h"

enum EStringEncoding {                  /* the name is from the Mac symbols, those of the values are ours */
    StringEncodingUtf8 = 0,
    StringEncodingUnicode = 1
};

struct CStrRep {                        /* the string itself, shared by all the CXStr that hold it */
    int refcount;
    int alloc;                          /* bytes there is room for */
    int length;                         /* without the 0: in characters, in UTF-8 in bytes */
    EStringEncoding encoding;
    void* cacheTable;                   /* +0x10: the table it came from, 0x100f9088 */
    union {
        char utf8[4];
        wchar_t unicode[2];
        CStrRep* next;                  /* in the list of unused ones */
    };
};

class CXStr {
public:
    CStrRep* rep;

    CXStr() : rep(0) {}
    CXStr(const char* s);                                           /* 0x100715a0 */
    CXStr(const wchar_t* s);                                        /* 0x10071610 */
    CXStr(const CXStr& from)                                        /* the copy the compiler made of it: 0x10070e90 */
    {
        if (from.rep) {
            int zero;
            int* volatile vp = &from.rep->refcount;
            INTERLOCKED_INCREMENT(vp, zero);
        }
        rep = from.rep;
    }
    ~CXStr()
    {
        if (rep)
            FreeRep(rep);
        rep = 0;
    }
    CXStr& operator=(const CXStr& from);                            /* 0x10071680 */
    CXStr& operator=(const char* s);                                /* 0x100716d0 */
    operator wchar_t*() const;                                      /* 0x100717d0 */
    long GetLength() const { return rep ? rep->length : 0; }
    wchar_t GetUnicode(long index) const;                           /* 0x10071750 */
    void SetEncoding(EStringEncoding encoding);                     /* 0x100717a0 */
    int PrintString(const char* format, ...);                       /* 0x10071810 */
    void Assure(long length, EStringEncoding encoding);             /* 0x100710f0 */
    CStrRep* AllocRepNoLock(long size, EStringEncoding encoding);   /* 0x10071390 */
    void FreeRep(CStrRep* old);                                     /* 0x10071470 */
    void FreeRepNoLock(CStrRep* old);                               /* 0x10071520 */
    static int Utf8ToUnicode(const char* from, wchar_t* to, int size);   /* 0x100718d0 */
    static int UnicodeToUtf8(const wchar_t* from, char* to, int size);   /* 0x10071a40 */
    static int LenUnicodeToUtf8(const wchar_t* from);                    /* built into Assure, 0x100710f0 */
};

class CMutexSyncCounted {               /* held while the lists of unused strings change; the name is from the PPC symbols */
public:
    char criticalSection[0x18];         /* +0x00: a CRITICAL_SECTION */
    int holdCount;                      /* +0x18: one more after each enter, one less before each leave */
    bool active;                        /* +0x1C: it is set up */

    CMutexSyncCounted();                /* 0x10070f20 */
    ~CMutexSyncCounted();               /* 0x10070f70 */
};

struct CXStrCacheEntry {                /* strings no longer used, by size; the last entry has size 0 */
    int size;
    CStrRep* unused;
};

/* These names are from the Mac symbols (support/CXStr.cpp). */
class CXStrSingleton {
public:
    static int active;                  /* 0x10646584: 1 while the lists may be used: set at the start, taken back at the exit */
};

extern int CMutexSync_isValid;          /* 0x10646834: how many critical sections there are; CMutexSync::isValid in the Mac symbols, but
                                           VC6's inline assembly (0x10070f20, 0x10070f70) takes no static member */
extern CMutexSyncCounted gCXStrAccess;  /* 0x10646560 */
extern CXStrCacheEntry gFreeLists[];    /* 0x100f9088 */
extern int gInErrorState;               /* 0x10646580: 1 when memory has run out */
#endif
