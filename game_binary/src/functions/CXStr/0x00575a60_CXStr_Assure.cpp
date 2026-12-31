extern char g_0x00809c74; // best guess: null_00h_00809c74
extern int g_0x0080a0ec; // best guess: EQReferenceCounter
// CXStr_Assure 0x00575a60
#include "Interlocked.h"
#include "CXStr.h"

typedef struct _RTL_CRITICAL_SECTION CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION*);

extern "C" void* __cdecl memcpy(void*, const void*, unsigned int);
#pragma intrinsic(memcpy)

extern "C" CRITICAL_SECTION g_CXStrCriticalSection;   // 0x00809c58


#pragma optimize("t", on)
#pragma optimize("y", off)

struct CXStrLock {
    CRITICAL_SECTION* cs;
    CXStrLock(CRITICAL_SECTION* p) : cs(p) {
        if (g_0x00809c74 && g_0x0080a0ec) {
            EnterCriticalSection(cs);
            int* volatile vp = (int*)((char*)cs + 0x18);
            int zero;
            INTERLOCKED_INCREMENT(vp, zero);
        }
    }
    ~CXStrLock() {
        if (g_0x00809c74) {
            CRITICAL_SECTION* c = cs;   // (placement): cs read once, between the two tests, as the binary's out-of-line copy 0x005759c0
            if (g_0x0080a0ec) {
                int* volatile vp = (int*)((char*)c + 0x18);   // the counter after the CRITICAL_SECTION (0x00809c58 + 0x18 = 0x00809c70), from the member as 0x005759c0
                int zero;
                INTERLOCKED_DECREMENT(vp, zero);
                LeaveCriticalSection(c);
            }
        }
    }
};

struct CStrRep {
    int refCount;   // +0
    int length;     // +4
    int field8;     // +8
    int encoding;   // +0xc
    int* owner;     // +0x10
    char data[1];   // +0x14
};

struct CXStr_h_5a60 {   // this function's view of CXStr: the rep typed
    CStrRep* rep;



};

// 0x00575a60
void CXStr::Assure(long requiredChars, int isUnicode)
{
    int size = (isUnicode == 1) ? requiredChars * 2 : requiredChars;
    if (((CXStr_h_5a60*)this)->rep == 0) {
        CXStrLock lock(&g_CXStrCriticalSection);   // 0x00809c58
        ((CXStr_h_5a60*)this)->rep = (CStrRep*)this->AllocRepNoLock(size, isUnicode);
    } else if (((CXStr_h_5a60*)this)->rep->refCount > 1 || ((CXStr_h_5a60*)this)->rep->encoding != isUnicode || ((CXStr_h_5a60*)this)->rep->length < size) {
        CXStrLock lock(&g_CXStrCriticalSection);   // 0x00809c58
        if (size < ((CXStr_h_5a60*)this)->rep->length) size = ((CXStr_h_5a60*)this)->rep->length;
        if (((CXStr_h_5a60*)this)->rep->encoding == 1 && isUnicode == 0) {
            int need = CXStr::LenUnicodeToUtf8((unsigned short*)(((CXStr_h_5a60*)this)->rep->data)) + 1;   // 0x005786c0
            if (size < need) size = need;
        }
        CStrRep* nr = (CStrRep*)this->AllocRepNoLock(size, isUnicode);
        if (nr) {
            if (nr->encoding == 0) {
                if (((CXStr_h_5a60*)this)->rep->encoding == 0) {
                    memcpy(nr->data, ((CXStr_h_5a60*)this)->rep->data, ((CXStr_h_5a60*)this)->rep->field8 + 1);
                    nr->field8 = ((CXStr_h_5a60*)this)->rep->field8;
                } else if (((CXStr_h_5a60*)this)->rep->encoding == 1) {
                    int r = CXStr::UnicodeToUtf8((unsigned short*)(((CXStr_h_5a60*)this)->rep->data), (char*)(nr->data), nr->length);   // 0x00578700
                    if (r < 0) { *(short*)nr->data = 0; nr->field8 = 0; }
                    else nr->field8 = r;
                }
            } else if (nr->encoding == 1) {
                if (((CXStr_h_5a60*)this)->rep->encoding == 1) {
                    memcpy(nr->data, ((CXStr_h_5a60*)this)->rep->data, ((CXStr_h_5a60*)this)->rep->field8 * 2 + 2);
                    nr->field8 = ((CXStr_h_5a60*)this)->rep->field8;
                } else if (((CXStr_h_5a60*)this)->rep->encoding == 0) {
                    int r = CXStr::Utf8ToUnicode((const char*)(((CXStr_h_5a60*)this)->rep->data), (unsigned short*)(nr->data), nr->length);   // 0x00578560
                    if (r < 0) { *(short*)nr->data = 0; nr->field8 = 0; }
                    else nr->field8 = r;
                }
            }
        }
        this->FreeRepNoLock((int*)((CXStr_h_5a60*)this)->rep);
        ((CXStr_h_5a60*)this)->rep = nr;
    }
}

#pragma optimize("", on)
