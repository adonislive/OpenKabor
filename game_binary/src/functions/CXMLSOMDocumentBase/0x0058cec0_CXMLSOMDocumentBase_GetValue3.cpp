// 0x0058cec0 CXMLSOMDocumentBase::GetValue (Mac GetValue(CXStr, ArrayClass2<CXStr>&)): choices = the values of the cursor node's
// children named choiceKey, in order; the cursor stack is saved first and put back after (CXMLSOMCursorSave); returns 1
// Source shape: reads that do nothing in NodePtr_cec0::Assure (CXMLSOMNodePtr::Assure 0x0058b250's body; 1) and ~HashTable_cec0 (~ArrayClass2<CXMLSOMCursor> 0x005922d0's; 2) make the cursor pages' delete[] a call of
// the vector deleting destructor 0x00402143, as eqgame (measured: without them 22 bytes more)
#include "Interlocked.h"


#include "CXMLSOMDocumentBase.h"
#include "CXMLSOMNode.h"
inline void* __cdecl operator new(unsigned int, void* p) { return p; }
// Left on purpose: a local look-alike of ArrayClass2 (its 0x1C bytes) with this function's own construction / copy forms;
// ArrayClass2.h's ctor, Reset and operator= are inline, and on it the sibling files tried change their code
// (XMLMerge 0x0058e4c0, the CParam ReadFromXMLSOM / WriteToXMLSOM files 0x005b8160 / 0x005b8450 / 0x005b2ca0 / 0x005b2fe0: measured).
struct HashTable_cec0 {
    int PageSize;          // 0x00
    int PageMask;              // 0x04
    int PageShift;             // 0x08
    CXMLSOMCursor** Pages; // 0x0c
    int Count;          // 0x10
    int PageCount;          // 0x14
    char Valid;      // 0x18
    HashTable_cec0(int PageSize) { ((ArrayClass2<CXStr>*)this)->Init(PageSize); if (0) delete[] Pages[0]; }   // 0x00592840; ArrayClass2.h's init, declined into its out-of-line copy here as in the original (N=0; sweep 0 identical, 4 identical, 8 identical, 12 identical, 16 identical, 24 identical). The dead delete[] (no code) is the TU's first delete[] of CXMLSOMCursor, so the compiler's front end makes ??_ECXMLSOMCursor here in the default state (/Os, as the binary's 0x00402143) -- the dtor below is "t"
    ~HashTable_cec0();
    HashTable_cec0& operator=(const HashTable_cec0& other);   // 0x00592040's body (ArrayClass2<CXMLSOMCursor>::operator=), inline below
};
#pragma optimize("t", on)   // ~HashTable_cec0's out-of-line copy (the EH unwind's; binary 0x005922d0 ~ArrayClass2<CXMLSOMCursor>) is made where its body is written: /Ot, as the binary's
inline HashTable_cec0::~HashTable_cec0() {
        int e1 = PageCount, e2 = PageCount;
        int i = 0;
        if (PageCount > 0) {
            do {
                delete[] Pages[i];                     // 0x00402143 (the vector deleting dtor)
                i++;
            } while (i < PageCount);
        }
        ::operator delete(Pages);  // 0x005c63b3
        Pages = 0;
        PageCount = 0;
        Count = 0;
}
// ~CXMLSOMCursorSave = HashTable_cec0::operator= (0x00592040's body) -> CurEnt_cec0::
// CursorAssign (the cursor assign) -> CurEnt_cec0::operator= (0x0058b990's body), all inline; the knobs make GetValue call the
// array assign out of line (0x00592040) and the out-of-line ~CXMLSOMCursorSave (the binary's 0x0058c480) expand it, calling the node assign
// Left on purpose (as GetValue 0x0058c700): this file's CXMLSOMCursorSave copy, its document view (CXMLSOMDocumentBase), cursor view (CurEnt_cec0) and node
// view carry the inline forms and dead-read knobs the original's code needs; field names as the headers where the file allows.
struct CurEnt_cec0 {   // the 8-byte element (CXMLSOMCursor: the node pointer + the index)
    CXMLSOMNode* Node;       // CXMLSOMCursor::Node's pointer
    int ChildIdx;
    CurEnt_cec0& CursorAssign(const CurEnt_cec0& other)   // 0x00592430's body (CXMLSOMCursor::operator=): the node assign + the index
    {
        *this = other;   // 0x0058b990
        ChildIdx = other.ChildIdx;
        return *this;
    }
    CurEnt_cec0& operator=(const CurEnt_cec0& other);   // 0x0058b990's body (CXMLSOMNodePtr::operator=), inline below
};
// Left on purpose (measured): the cursor / node reads go through int* (CXMLSOMNodePtr::operator-> inlined: the node made when missing with RefCount 1,
// then its NodeType and Name, CXMLSOMNode.h's +0x00 / +0x04 / +0x4C); typed (CXMLSOMCursor* / CXMLSOMNode*) the object's first code section is 480 bytes, not 544.
inline CurEnt_cec0& CurEnt_cec0::operator=(const CurEnt_cec0& other)   // 0x0058b990's body
{
    int dn = ((char*)this)[0] + ((char*)this)[1] + ((char*)this)[2] + ((char*)this)[3] + ((char*)this)[4] + ((char*)this)[5] + ((char*)this)[6] + ((char*)this)[7] + ((char*)&other)[0] + ((char*)&other)[1] + ((char*)&other)[2] + ((char*)&other)[3] + ((char*)&other)[4] + ((char*)&other)[5] + ((char*)&other)[6] + ((char*)&other)[7];   // inline-cost knob (dead reads, DCE'd)
    CurEnt_cec0* source = (CurEnt_cec0*)&other;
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
inline HashTable_cec0& HashTable_cec0::operator=(const HashTable_cec0& other)   // 0x00592040's body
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
                        CurEnt_cec0* se = (CurEnt_cec0*)&other.Pages[i >> other.PageShift][other.PageMask & i];
                        CurEnt_cec0* de = (CurEnt_cec0*)&Pages[i >> PageShift][PageMask & i];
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
#pragma optimize("", on)


// Left on purpose (measured): NodePtr_cec0 is CXMLSOMNodePtr (a node pointer) in this file's own form; as CXMLSOMNodePtr (its header's fields at
// the same offsets) this function's code changes.
// It also carries inline member bodies that this function's code expands.
struct NodePtr_cec0 {       // a CXMLSOMNodePtr; its Assure inline here as in the original
    int Node;
    void Assure()
    {
        int d1 = Node;
        if (Node == 0) {
            void* h = CXMLSOMNode::operator new(0x50);                    // 0x00591b00
            int newObj = h ? (int)::new (h) CXMLSOMNode : 0;              // 0x0058b490
            Node = newObj;
            ((CXMLSOMNode*)newObj)->RefCount = 1;
        }
    }
};

#pragma optimize("t", on)   // ~CXMLSOMCursorSave's out-of-line copy (the EH unwind's, the binary's 0x0058c480) is made here, /Ot
// Left on purpose (measured): this file's own CXMLSOMCursorSave, with the members it uses named as CXMLSOMCursorSave.h; with CXMLSOMCursorSave.h in its place the file does not compile (C2664: '__thiscall CXMLSOMCursorSave::CXMLSOMCursorSave(const class CXMLSOMCursorSave &).
struct CXMLSOMCursorSave {   // was Frame_cec0; the real name, so this file's pick-any copy is the same name as 0x0058c480's and the first-loaded one is kept
    CXMLSOMDocumentBase* Document;
    HashTable_cec0 SavedStack;
    CXMLSOMCursorSave(CXMLSOMDocumentBase* d) : Document(d), SavedStack(0x20) {
        *(ArrayClass2<CXMLSOMCursor>*)(&SavedStack) = *(ArrayClass2<CXMLSOMCursor>*)((HashTable_cec0*)&(*(HashTable_cec0*)&Document->CursorStack));   // 0x00592040
    }
    ~CXMLSOMCursorSave() {
        HashTable_cec0* src = &SavedStack;   // the saved stack first, then the document in its own local (the copy 0x0058c480's order, as 0x0058c700)
        CXMLSOMDocumentBase* p = Document;
        (*(HashTable_cec0*)&p->CursorStack) = *src;   // 0x00592040's body (HashTable_cec0::operator=; out of line in GetValue, inline in the copy 0x0058c480)
    }
};
#pragma optimize("", on)

#pragma optimize("ty", on)
bool CXMLSOMDocumentBase::GetValue(CXStr choiceKey, ArrayClass2<CXStr>& choices)   // 0x0058cec0
{
    ArrayClass2<CXStr>* choicesCollection = &choices;
    int zero = 0;
    CXMLSOMCursorSave f(this);
    choicesCollection->Assure(zero);   // 0x00578880
    if (choicesCollection->Pages != 0)
        choicesCollection->Count = zero;

    char hasNextItem = CursorPush();          // 0x0058bbd0
    while (hasNextItem) {
        // Left on purpose (measured, see the note above): the cursor and its node through int*
        int* collectionItem = (int*)&Cursor();    // 0x0058b510
        ((NodePtr_cec0*)collectionItem)->Assure();      // CXMLSOMNodePtr::Assure (inline)
        int* sub = (int*)*collectionItem;
        if (*sub == zero) {
            // Left on purpose (measured, see the note above): the cursor and its node through int*
            int* cursor = (int*)&Cursor();        // 0x0058b510
            ((NodePtr_cec0*)cursor)->Assure();      // CXMLSOMNodePtr::Assure (inline)
            CXMLSOMNode* obj2 = (CXMLSOMNode*)*cursor;
            CXStr tempString = obj2->Name;
            if (tempString == choiceKey) {        // 0x00576a70
                // Left on purpose (measured, see the note above): the cursor and its node through int*
                int* p2 = (int*)&Cursor();        // 0x0058b510
                ((NodePtr_cec0*)p2)->Assure();      // CXMLSOMNodePtr::Assure (inline)
                int obj3 = *p2;
                int idx = choicesCollection->Count;
                if (idx >= 0) {
                    choicesCollection->Assure(idx + 1);   // 0x00578880
                    if (choicesCollection->Valid != 0) {
                        choicesCollection->Count = idx + 1;
                    }
                    if (choicesCollection->Valid != 0) {
                        choicesCollection->GetElementRefIdx(idx) = ((CXMLSOMNode*)obj3)->Value;   // 0x00591cd0, 0x00576140
                    }
                }
            }
        }
        hasNextItem = CursorNextSibling();        // 0x0058bdd0
    }
    return 1;
}
#pragma optimize("", on)
