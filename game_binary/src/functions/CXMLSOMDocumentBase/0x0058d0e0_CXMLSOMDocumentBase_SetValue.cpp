// 0x0058d0e0 CXMLSOMDocumentBase::SetValue (Mac, MMOBUGS bool SetValue(CXStr, CXStr)): a new child of the cursor's node
// (CursorNewChild 0x0058b550) named propertyName with the value propertyValue; the cursor stack is saved first and put back after
// (CXMLSOMCursorSave, its destructor 0x0058c480); returns 1
// Source shape: eqgame's exception tables (five states: the two parameters, then the saved stack, the whole CXMLSOMCursorSave, and the
// saved stack again) show one object (the document, then the saved stack) whose destructor 0x0058c480 copies the stack back: this is
// held in that object, not in a separate local
#include "Interlocked.h"



#include "CXMLSOMDocumentBase.h"
#include "CXMLSOMNode.h"
#pragma optimize("t", on)
inline void* __cdecl operator new(unsigned int, void* p) { return p; }





// Left on purpose: a local look-alike of ArrayClass2 (its 0x1C bytes) with this function's own construction / copy forms;
// ArrayClass2.h's ctor, Reset and operator= are inline, and on it the sibling files tried change their code
// (XMLMerge 0x0058e4c0, the CParam ReadFromXMLSOM / WriteToXMLSOM files 0x005b8160 / 0x005b8450 / 0x005b2ca0 / 0x005b2fe0: measured).
struct HashTable_8d {
    int PageSize;
    unsigned int PageMask;
    int PageShift;
    CXMLSOMCursor** Pages;
    int Count;
    int PageCount;
    char Valid;

    HashTable_8d(int cap) { int dsum = ((char*)this)[0] + ((char*)this)[1] + ((char*)this)[2] + ((char*)this)[3] + ((char*)this)[4] + ((char*)this)[5] + ((char*)this)[6] + ((char*)this)[7]; ((ArrayClass2<CXStr>*)this)->Init(cap); }   // 0x00592840; dsum = dead reads, which set the inlining: ArrayClass2.h's init declined into its out-of-line copy as in the original (N=8; sweep 0 484 B, 4 identical, 8 identical, 12 identical, 16 identical, 24 identical)

    ~HashTable_8d() {                      // 0x005922d0, inlined at the tail
        int j;
        for (j = 0; j < PageCount; j++) {
            delete[] (CXMLSOMCursor*)Pages[j];          // 0x00402143 (the vector deleting dtor)
        }
        ::operator delete(Pages);  // 0x005c63b3
        Pages = 0;
        PageCount = 0;
        Count = 0;
    }
    HashTable_8d& operator=(const HashTable_8d& other);   // 0x00592040's body (ArrayClass2<CXMLSOMCursor>::operator=), inline below
};

// (as GetValue 0x0058c700): ~CXMLSOMCursorSave = HashTable_8d::operator= (0x00592040's body)
// -> CurEnt_d0e0::CursorAssign (the cursor assign) -> CurEnt_d0e0::operator= (0x0058b990's body), all inline; the knobs make
// SetValue call the array assign out of line (0x00592040) and the out-of-line ~CXMLSOMCursorSave (the EH unwind's, the binary's
// 0x0058c480) expand it, calling the node assign (0x0058b990)
// Left on purpose (as GetValue 0x0058c700): this file's CXMLSOMCursorSave copy, its document view (CXMLSOMDocumentBase), cursor view (CurEnt_d0e0) and node
// view carry the inline forms and dead-read knobs the original's code needs; field names as the headers where the file allows.
struct CurEnt_d0e0 {   // the 8-byte element (CXMLSOMCursor: the node pointer + the index)
    CXMLSOMNode* Node;       // CXMLSOMCursor::Node's pointer
    int ChildIdx;
    CurEnt_d0e0& CursorAssign(const CurEnt_d0e0& other)   // 0x00592430's body (CXMLSOMCursor::operator=): the node assign + the index
    {
        *this = other;   // 0x0058b990
        ChildIdx = other.ChildIdx;
        return *this;
    }
    CurEnt_d0e0& operator=(const CurEnt_d0e0& other);   // 0x0058b990's body (CXMLSOMNodePtr::operator=), inline below
};
// Left on purpose (measured): the cursor / node reads go through int* (CXMLSOMNodePtr::operator-> inlined: the node made when missing with RefCount 1,
// then its NodeType and Name, CXMLSOMNode.h's +0x00 / +0x04 / +0x4C); typed (CXMLSOMCursor* / CXMLSOMNode*) the object's first code section is 432 bytes, not 464.
inline CurEnt_d0e0& CurEnt_d0e0::operator=(const CurEnt_d0e0& other)   // 0x0058b990's body
{
    int dn = ((char*)this)[0] + ((char*)this)[1] + ((char*)this)[2] + ((char*)this)[3] + ((char*)this)[4] + ((char*)this)[5] + ((char*)this)[6] + ((char*)this)[7] + ((char*)&other)[0] + ((char*)&other)[1] + ((char*)&other)[2] + ((char*)&other)[3] + ((char*)&other)[4] + ((char*)&other)[5] + ((char*)&other)[6] + ((char*)&other)[7];   // inline-cost knob (dead reads, DCE'd)
    CurEnt_d0e0* source = (CurEnt_d0e0*)&other;
    if (this != source) {
        ((CXMLSOMNodePtr*)source)->Assure();   // 0x0058b250
        CXMLSOMNode* old = Node;
        CXMLSOMNode* newObj = source->Node;
        if (old != newObj) {
            if (old) {
                int refcount = old->RefCount;
                refcount--;
                old->RefCount = refcount;
                CXMLSOMNode* obj2 = Node;
                int rc = obj2->RefCount;
                if (rc <= 0 && obj2) {
                    obj2->~CXMLSOMNode();   // 0x004023da
                    CXMLSOMNode::operator delete(obj2);   // 0x00591c40
                }
            }
            CXMLSOMNode* src = source->Node;
            Node = src;
            if (src) {
                src->RefCount++;
            }
        }
    }
    return *this;
}
inline HashTable_8d& HashTable_8d::operator=(const HashTable_8d& other)   // 0x00592040's body
{
    int dk = ((char*)this)[0] + ((char*)this)[1] + ((char*)this)[2] + ((char*)this)[3] + ((char*)this)[4] + ((char*)this)[5] + ((char*)this)[6] + ((char*)this)[7] + ((char*)this)[8] + ((char*)this)[9] + ((char*)this)[10] + ((char*)this)[11] + ((char*)this)[12] + ((char*)this)[13] + ((char*)this)[14] + ((char*)this)[15] + ((char*)this)[16] + ((char*)this)[17] + ((char*)this)[18] + ((char*)this)[19] + ((char*)this)[20] + ((char*)this)[21] + ((char*)this)[22] + ((char*)this)[23] + ((char*)this)[24] + ((char*)this)[25] + ((char*)this)[26] + ((char*)this)[27] + ((char*)this)[28] + ((char*)this)[29] + ((char*)this)[30] + ((char*)this)[31] + ((char*)this)[32] + ((char*)this)[33] + ((char*)this)[34] + ((char*)this)[35] + ((char*)this)[36] + ((char*)this)[37] + ((char*)this)[38] + ((char*)this)[39] + ((char*)this)[40] + ((char*)this)[41] + ((char*)this)[42] + ((char*)this)[43] + ((char*)this)[44] + ((char*)this)[45] + ((char*)this)[46] + ((char*)this)[47];   // inline-cost knob (dead reads, DCE'd)
    if (this != &other) {
        ((ArrayClass2<CXMLSOMCursor>*)this)->Assure(0);   // 0x00592130
        if (Pages != 0)
            Count = 0;
        if (other.Count != 0) {
            ((ArrayClass2<CXMLSOMCursor>*)this)->Assure(other.Count);   // 0x00592130
            if (Valid != 0) {
                int i = 0;
                if (other.Count > 0) {
                    do {
                        CurEnt_d0e0* se = (CurEnt_d0e0*)&other.Pages[i >> other.PageShift][other.PageMask & i];
                        CurEnt_d0e0* de = (CurEnt_d0e0*)&Pages[i >> PageShift][PageMask & i];
                        de->CursorAssign(*se);   // 0x00592430
                        i++;
                    } while (i < other.Count);
                }
            }
            Count = other.Count;
        }
    }
    return *this;
}

// Left on purpose (measured): NodePtr_8d is CXMLSOMNodePtr (a node pointer) in this file's own form; as CXMLSOMNodePtr (its header's fields at
// the same offsets) this function's code changes.
// It also carries inline member bodies that this function's code expands.
struct NodePtr_8d {         // a CXMLSOMNodePtr; its Assure inline here as in the original
    int Node;
    void Assure()
    {
        if (Node == 0) {
            void* p = CXMLSOMNode::operator new(0x50);      // 0x00591b00
            int n = p ? (int)::new (p) CXMLSOMNode : 0;     // 0x0058b490
            Node = n;
            ((CXMLSOMNode*)n)->RefCount = 1;
        }
    }
};

// Left on purpose (measured): this file's own CXMLSOMCursorSave, with the members it uses named as CXMLSOMCursorSave.h; with CXMLSOMCursorSave.h in its place the file does not compile (C2511: 'CXMLSOMCursorSave::CXMLSOMCursorSave': overloaded member function 'void (struc).
struct CXMLSOMCursorSave {   // was HashGuard_8d; the real name, so this file's pick-any copy is the same name as 0x0058c480's and the first-loaded one is kept
    CXMLSOMDocumentBase* Document;      // +0x00
    HashTable_8d SavedStack;    // +0x04
    CXMLSOMCursorSave(CXMLSOMDocumentBase* s);
    ~CXMLSOMCursorSave();      // 0x0058c480
};


inline CXMLSOMCursorSave::CXMLSOMCursorSave(CXMLSOMDocumentBase* s) : Document(s), SavedStack(0x20)
{
    HashTable_8d* h = (HashTable_8d*)&(*(HashTable_8d*)&Document->CursorStack);      // the document's cursor stack
    if (&SavedStack != h) {
        ((ArrayClass2<CXMLSOMCursor>*)(&SavedStack))->CXMLSOMNode_resizeHashTable(0);
        if (h->Count != 0) {
            ((ArrayClass2<CXMLSOMCursor>*)(&SavedStack))->Assure(h->Count);   // 0x00592130
            if (SavedStack.Valid) {
                int i;
                for (i = 0; i < h->Count; i++) {
                    ((ArrayClass2<CXMLSOMCursor>*)(&SavedStack))->GetElementRefIdx(i) = ((ArrayClass2<CXMLSOMCursor>*)h)->GetElementRefIdx(i);   // 0x00592490, 0x00592430
                }
            }
            SavedStack.Count = h->Count;
        }
    }
}

inline CXMLSOMCursorSave::~CXMLSOMCursorSave()
{
    HashTable_8d* src = &SavedStack;   // the saved stack first, then the document in its own local (the copy 0x0058c480's order, as 0x0058c700)
    CXMLSOMDocumentBase* p = Document;
    (*(HashTable_8d*)&p->CursorStack) = *src;   // 0x00592040's body (HashTable_8d::operator=; out of line in SetValue, inline in the copy 0x0058c480)
}

bool CXMLSOMDocumentBase::SetValue(CXStr propertyName, CXStr propertyValue)   // 0x0058d0e0
{
    CXMLSOMCursorSave guard(this);
    CursorNewChild();                       // 0x0058b550
    // Left on purpose (measured, see the note above): the cursor and its node through int*
    int* cur = (int*)&Cursor();             // 0x0058b510
    ((NodePtr_8d*)cur)->Assure();      // CXMLSOMNodePtr::Assure (inline)
    // Source shape: the node in its own local (sub), as CursorFind 0x0058bed0 has it; cur is reassigned by the next call
    int* sub = (int*)*cur;
    ((CXMLSOMNode*)sub)->Name = propertyName;      // 0x00576140
    // Left on purpose (measured, see the note above): the cursor and its node through int*
    cur = (int*)&Cursor();                  // 0x0058b510
    ((NodePtr_8d*)cur)->Assure();      // CXMLSOMNodePtr::Assure (inline)
    cur = (int*)*cur;
    ((CXMLSOMNode*)cur)->Value = propertyValue;    // 0x00576140
    return 1;
}
