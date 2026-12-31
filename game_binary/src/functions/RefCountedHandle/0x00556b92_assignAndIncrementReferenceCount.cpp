#include "SoundManager.h"
struct Collection { ~Collection(); };   // the collection class's dtor 0x0055646d

// 0x00556b92 assignAndIncrementReferenceCount
// __EH_prolog style SEH, this=EDI, RET 8 (2 stack params)

#pragma optimize("s", on)

struct RefObj_556b92 {
    int unk0;      // +0x00
    int unk4;      // +0x04
    int unk8;      // +0x08
    int refCount;  // +0x0C
    void freeMemoryIfNotNull();  // 0x0055646d member function
};

struct Creator {   // the ref-counted value class (BitArray family): was Holder_556b92 + the by-value PassVal_556b92 (4-byte ref) and int
    RefObj_556b92* m_object;  // +0x00
    int m_other;              // +0x04
    Creator(const Creator&);  // 0x00556b7c
    ~Creator();               // 0x00556bf1
    Creator& operator=(Creator rhs);
};


// 0x00556b92
Creator& Creator::operator=(Creator rhs) {   // was Holder_556b92::g_0x00556b92(PassVal_556b92 val, int newOther)
    RefObj_556b92* old = m_object;
    if (old->refCount) {
        old->refCount--;
    } else if (old) {
        ((Collection*)(old))->~Collection(); // 0x0055646d
        ::operator delete(old);  // 0x005c63b3
    }
    m_object = rhs.m_object;
    rhs.m_object->refCount++;
    m_other = rhs.m_other;
    return *this;
}
