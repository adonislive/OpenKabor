// 0x0058c700 CXMLSOMDocumentBase::GetValue (Mac, MMOBUGS bool GetValue(CXStr, CXStr&)): outValue = the value of the cursor node's
// child named propertyName (CursorFieldFind 0x0058c5a0); the cursor stack is saved first and put back after (CXMLSOMCursorSave, its
// destructor 0x0058c480); returns whether it found the child
#include "Interlocked.h"

#include "CXMLSOMDocumentBase.h"
#include "CXMLSOMNode.h"
inline void* __cdecl operator new(unsigned int, void* p) { return p; }

// Left on purpose: a local look-alike of ArrayClass2 (its 0x1C bytes) with this function's own construction / copy forms;
// ArrayClass2.h's ctor, Reset and operator= are inline, and on it the sibling files tried change their code
// (XMLMerge 0x0058e4c0, the CParam ReadFromXMLSOM / WriteToXMLSOM files 0x005b8160 / 0x005b8450 / 0x005b2ca0 / 0x005b2fe0: measured).
struct HashTable_ct {
    int PageSize; int PageMask; int PageShift; CXMLSOMCursor** Pages; int Count; int PageCount; char Valid;
    HashTable_ct(int cap) { int dsum = ((char*)this)[0] + ((char*)this)[1] + ((char*)this)[2] + ((char*)this)[3] + ((char*)this)[4] + ((char*)this)[5] + ((char*)this)[6] + ((char*)this)[7]; ((ArrayClass2<CXStr>*)this)->Init(cap); }   // 0x00592840; dsum = dead reads, which set the inlining: ArrayClass2.h's init declined into its out-of-line copy as in the original (N=8; 0 inlines it, 4-24 identical)
    ~HashTable_ct() {
        int j = 0;
        if (PageCount > 0) {
            do {
                CXMLSOMCursor* page = Pages[j];
                delete[] page;
                j++;
            } while (j < PageCount);
        }
        ::operator delete(Pages); Pages = 0; PageCount = 0; Count = 0;  // 0x005c63b3
    }
    HashTable_ct& operator=(const HashTable_ct& other);   // 0x00592040's body (ArrayClass2<CXMLSOMCursor>::operator=), inline below
};

// Left on purpose: this file's CXMLSOMCursorSave, CXMLSOMDocumentBase (the document: its cursor stack at +0x08) and
// CurEnt_c700 (a cursor) carry the inline forms and dead-read knobs the original's code needs; field names as the headers.
// The scope guard: its constructor copies the document's cursor stack into SavedStack, its destructor (0x0058c480) copies it back;
// eqgame's unwind entries: SavedStack during the constructor's body, the whole guard, SavedStack during the destructor's body
struct CXMLSOMCursorSave {   // was Frame; the real name, so this file's pick-any copy is the same name as 0x0058c480's and the first-loaded one is kept
    CXMLSOMDocumentBase* Document; HashTable_ct SavedStack;
    CXMLSOMCursorSave(CXMLSOMDocumentBase* t);
    ~CXMLSOMCursorSave();
};


#pragma optimize("t", on)
// ~CXMLSOMCursorSave = HashTable_ct::operator= (0x00592040's body) -> CurEnt_c700:
// CursorAssign (the cursor assign) -> CurEnt_c700::operator= (0x0058b990's body, the node assign), all inline; the knobs make
// GetValue call the array assign out of line (0x00592040) and the out-of-line ~CXMLSOMCursorSave (the EH unwind's, the binary's 0x0058c480)
// expand it while calling the node assign (0x0058b990)
// Left on purpose (measured): CurEnt_c700 is CXMLSOMCursor (a cursor (the node pointer + the child index)) in this file's own form; as CXMLSOMCursor (its header's fields at
// the same offsets) the file does not compile (C2059: syntax error : ')').
// It also carries inline member bodies (with their dead-read knobs) that this function's code expands.
struct CurEnt_c700 {   // the 8-byte element (CXMLSOMCursor: the node pointer + the index)
    CXMLSOMNode* Node;
    int ChildIdx;
    CurEnt_c700& CursorAssign(const CurEnt_c700& other)   // 0x00592430's body (CXMLSOMCursor::operator=): the node assign + the index
    {
        *this = other;   // 0x0058b990
        ChildIdx = other.ChildIdx;
        return *this;
    }
    CurEnt_c700& operator=(const CurEnt_c700& other);   // 0x0058b990's body (CXMLSOMNodePtr::operator=), inline below
};
inline CurEnt_c700& CurEnt_c700::operator=(const CurEnt_c700& other)   // 0x0058b990's body
{
    int dn = ((char*)this)[0] + ((char*)this)[1] + ((char*)this)[2] + ((char*)this)[3] + ((char*)this)[4] + ((char*)this)[5] + ((char*)this)[6] + ((char*)this)[7] + ((char*)&other)[0] + ((char*)&other)[1] + ((char*)&other)[2] + ((char*)&other)[3] + ((char*)&other)[4] + ((char*)&other)[5] + ((char*)&other)[6] + ((char*)&other)[7];   // inline-cost knob (dead reads, DCE'd)
    CurEnt_c700* source = (CurEnt_c700*)&other;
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
inline HashTable_ct& HashTable_ct::operator=(const HashTable_ct& other)   // 0x00592040's body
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
                        CurEnt_c700* se = (CurEnt_c700*)&other.Pages[i >> other.PageShift][other.PageMask & i];
                        CurEnt_c700* de = (CurEnt_c700*)&Pages[i >> PageShift][PageMask & i];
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
inline CXMLSOMCursorSave::CXMLSOMCursorSave(CXMLSOMDocumentBase* t) : Document(t), SavedStack(0x20)
{
    HashTable_ct* src = (HashTable_ct*)&(*(HashTable_ct*)&Document->CursorStack);

    if (&SavedStack != src) {
        ((ArrayClass2<CXMLSOMCursor>*)(&SavedStack))->CXMLSOMNode_resizeHashTable(0);
        if (src->Count != 0) {
            ((ArrayClass2<CXMLSOMCursor>*)(&SavedStack))->Assure(src->Count);   // 0x00592130
            if (SavedStack.Valid) {
                for (int i = 0; i < src->Count; i++) {
                    ((ArrayClass2<CXMLSOMCursor>*)(&SavedStack))->GetElementRefIdx(i) = ((ArrayClass2<CXMLSOMCursor>*)src)->GetElementRefIdx(i);   // 0x00592490, 0x00592430
                }
            }
            SavedStack.Count = src->Count;
        }
    }
}
inline CXMLSOMCursorSave::~CXMLSOMCursorSave()
{
    HashTable_ct* src = &SavedStack;   // the saved stack first, then the document in its own local (the copy 0x0058c480's order); without p, or with a named dest, GetValue or the copy differ
    CXMLSOMDocumentBase* p = Document;
    (*(HashTable_ct*)&p->CursorStack) = *src;   // 0x00592040's body (HashTable_ct::operator=; out of line in GetValue, inline in the copy 0x0058c480)
}

bool CXMLSOMDocumentBase::GetValue(CXStr propertyName, CXStr& outValue)   // 0x0058c700
{
    bool valueFound = 0;
    CXMLSOMCursorSave f(this);
    if (CursorFieldFind(propertyName)) {          // 0x0058c5a0
        CXMLSOMCursor* cursor = &Cursor();            // 0x0058b510
        if (cursor->Node.Node == 0) {
            void* obj = CXMLSOMNode::operator new(0x50);       // 0x00591b00
            CXMLSOMNode* v;
            if (obj) v = ::new (obj) CXMLSOMNode;         // 0x0058b490
            else v = 0;
            cursor->Node.Node = v;
            v->RefCount = 1;
        }
        CXMLSOMNode* node = cursor->Node.Node;
        outValue = node->Value;    // 0x00576140
        valueFound = 1;
    }

    return valueFound;   // ~CXMLSOMCursorSave copies SavedStack back
}
#pragma optimize("", on)
