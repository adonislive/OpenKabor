extern char* g_0x0062a978; // best guess: emptyStr -- a pointer to the empty string g_0x0062ffe0 (was extern int)

// 0x00577e80 CXStr::operator char* (Mac / PPC operator char*() const): the narrow text, the string converted to it in place first


struct CXStrRep {
    int refcount;     // 0
    int alloc;        // 4
    int length;       // 8
    int field_0c;     // 0xc
    int field_10;     // 0x10
    char Text;        // 0x14
};

#include "CXStr.h"

#pragma optimize("t", on)
CXStr::operator char*() const   // 0x00577e80
{
    if (!rep)
        return g_0x0062a978;
    int enc = ((CXStrRep*)rep)->field_0c;
    if (!enc)
        return &((CXStrRep*)rep)->Text;
    ((CXStr*)this)->SetEncoding(0);   // 0x00577e50 (a const member that converts the string in place)
    if (!rep)
        return g_0x0062a978;
    return &((CXStrRep*)rep)->Text;
}
#pragma optimize("", on)
