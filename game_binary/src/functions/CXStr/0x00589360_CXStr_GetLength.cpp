
// 0x00589360 CXStr::GetLength (MMOBUGS GetLength() const): the length (the rep's +0x08), 0 for an empty string
struct CXStrRep_g {
    char pad[8];
    int field_08;
};
#include "CXStr.h"
#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
long CXStr::GetLength() const   // 0x00589360
{
    if (rep)
        return ((CXStrRep_g*)rep)->field_08;
    return 0;
}
// Link-steering item, NOT recovered source: eqgame's 0x00589370 (after this
// file's function) is kept from ParseSTML 0x005826a0's object (class B1: that object needs the body). The same code under a name of
// its own makes this object emit an identical pick-any copy here; the identical-code fold keeps one (the final OBJECT_FIRST re-tune
// decides). The pointer makes VC6 emit the copy; /OPT:REF drops it.
struct Node { Node* next; };   // 0x005826a0's list node (next at +0)
struct dtor_Blk2_key {   // 0x00589370's code (0x005826a0's ~Blk2 = ~NodeList, the free loop)
    Node* head;
    void key();
};
inline void dtor_Blk2_key::key()
{
    while (head) { Node* p = head; head = p->next; ::operator delete(p); }
}
__declspec(selectany) void (dtor_Blk2_key::*dtor_Blk2_key_ref)() = &dtor_Blk2_key::key;
