// CHashCXStrInt32::KeyToBin (0x005adcf0) -- the key's bin: a 4-bit shift hash of its characters, & 0xFFF
// (MMOBUGS EQClasses.h:2277 int KeyToBin(const CXStr&) const)
#pragma optimize("t", on)
// Left on purpose: CXStrRep is the CXStr rep's layout (the reference count, the allocated size, the length, ...); the source has
// no class for the rep (CXStr.h keeps it as int rep), so this file declares the part it reads.
struct CXStrRep {
    char pad0[8];
    int length;          // +0x08
    int flag_external;   // +0x0c
    int pad2;            // +0x10
    char inline_data[1]; // +0x14
};
#include "CHashCXStrInt32.h"

int CHashCXStrInt32::KeyToBin(const CXStr& key) const   // 0x005adcf0
{
    const CXStr* s = &key;
    unsigned int hash = 0;
    int i = 0;
    while (true) {
        CXStrRep* rep = (CXStrRep*)s->rep;
        int len;
        if (rep != 0)
            len = rep->length;
        else
            len = 0;
        if (i >= len)
            break;
        char c;
        if (rep == 0) {
            c = 0;
        } else if (i >= rep->length) {
            c = 0;
        } else if (rep->flag_external == 0) {
            c = rep->inline_data[i];
        } else {
            c = ((CXStr*)s)->GetChar(i);
        }
        hash <<= 4;
        hash += (unsigned int)(int)(signed char)c;
        unsigned int top = hash & 0xf0000000;
        if (top != 0) {
            hash ^= (top >> 24);
        }
        hash &= ~top;
        i++;
    }
    return hash & 0xfff;
}
