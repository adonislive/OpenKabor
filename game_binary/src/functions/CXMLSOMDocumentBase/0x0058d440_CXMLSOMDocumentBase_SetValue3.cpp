#include "CXStr.h"   // first, before any optimize pragma: CXStr's out-of-line ~CXStr / copy ctor take the binary's /Os forms (CXStr checklist item 15)
// 0x0058d440 CXMLSOMDocumentBase::SetValue (Mac SetValue(CXStr, const ArrayClass2<CXStr>&)): one new node per value, each named
// choiceText: the first a child of the cursor's node (CursorNewChild 0x0058b550), the rest its siblings (CursorNewSibling 0x0058b780);
// the cursor stack is saved first and put back after (CXMLSOMCursorSave); returns true
#pragma optimize("t", on)
#include "CXMLSOMDocumentBase.h"
#include "CXMLSOMNode.h"
inline void* __cdecl operator new(unsigned int, void* p) { return p; }
// Left on purpose: a local look-alike of ArrayClass2 (its 0x1C bytes) with this function's own construction / copy forms;
// ArrayClass2.h's ctor, Reset and operator= are inline, and on it the sibling files tried change their code
// (XMLMerge 0x0058e4c0, the CParam ReadFromXMLSOM / WriteToXMLSOM files 0x005b8160 / 0x005b8450 / 0x005b2ca0 / 0x005b2fe0: measured).
struct HashTable_ct {
    int PageSize;
    unsigned int PageMask;
    int PageShift;
    CXMLSOMCursor** Pages;
    int Count;
    int PageCount;
    char Valid;
    HashTable_ct(int cap) { int dsum = ((char*)this)[0] + ((char*)this)[1] + ((char*)this)[2] + ((char*)this)[3] + ((char*)this)[4] + ((char*)this)[5] + ((char*)this)[6] + ((char*)this)[7]; ((ArrayClass2<CXStr>*)this)->Init(cap); }   // 0x00592840; dsum = dead reads, which set the inlining: ArrayClass2.h's init declined into its out-of-line copy as in the original (N=8; sweep 0 575 B, 4 identical, 8 identical, 12 diff +0x00f4, 16 diff +0x00f4, 24 diff +0x00f4)

    ~HashTable_ct() {
        int j = 0;
        if (PageCount > 0) {
            do {
                CXMLSOMCursor* page = Pages[j];
                delete[] page;
                j++;
            } while (j < PageCount);
        }
        ::operator delete(Pages);  // 0x005c63b3
        Pages = 0;
        PageCount = 0;
        Count = 0;
    }
    HashTable_ct& operator=(const HashTable_ct& other);   // 0x00592040's body (ArrayClass2<CXMLSOMCursor>::operator=), inline below
};


// Left on purpose: HT_plain -- see the note above HashTable_ct.
struct HT_plain {
    char data[0x1c];
    HT_plain(int cap) { int dsum = ((char*)this)[0] + ((char*)this)[1] + ((char*)this)[2] + ((char*)this)[3] + ((char*)this)[4] + ((char*)this)[5] + ((char*)this)[6] + ((char*)this)[7]; ((ArrayClass2<CXStr>*)this)->Init(cap); }   // 0x00592840; dsum = dead reads, which set the inlining: ArrayClass2.h's init declined into its out-of-line copy as in the original (N=8; sweep 0 575 B, 4 identical, 8 identical, 12 diff +0x00f4, 16 diff +0x00f4, 24 diff +0x00f4)
};

struct CXStrM {
    int rep;
    CXStrM() { rep = 0; }
};

// the node pool's data and imports, declared as the definer 0x00591c40 (CXMLSOMNode::operator delete) declares them
extern int g_CXMLSOMAllocLockDepth; // 0x00809d20; the lock's count (with g_CXMLSOMAllocLock, Mac / MMOBUGS's CXMLSOMNode::mutexAccess)
extern int g_0x0080a0ec; // raised by the lock's ctor, lowered by its dtor, tested by each lock (Mac / MMOBUGS's CMutexSync has one static int, isValid)
extern "C" void* g_0x00809d24;
// Left on purpose: CRITICAL_SECTION is Win32's (0x18 bytes), declared here by its size with the imports this file calls, so the
// file needs no <windows.h> (as rdplib.h spells its locks).
struct CRITICAL_SECTION { int dummy[6]; };
extern "C" CRITICAL_SECTION g_CXMLSOMAllocLock;   // 0x00809d08
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION*);

// Left on purpose (measured): ChoiceObj is CXMLSOMNode (a node) in this file's own form; as CXMLSOMNode (its header's fields at
// the same offsets) this function's code changes.
// It also carries inline member bodies that this function's code expands.
struct ChoiceObj {
    int NodeType;
    CXStrM Name;
    CXStrM Value;
    HT_plain Attributes;
    HT_plain Children;
    int SourceFile;
    int SourceLine;
    int RefCount;
    void* operator new(unsigned int s) { return CXMLSOMNode::operator new(s); }   // 0x00591b00
    void operator delete(void* objectPtr);   // 0x00591c40's body, defined at the end of this file (see there)
    ChoiceObj() : Attributes(0x20), Children(0x20)
    {
        SourceFile = 0;
        RefCount = 1;
        NodeType = 0;
        SourceLine = -1;
    }
};

// (as GetValue 0x0058c700): ~CXMLSOMCursorSave = HashTable_ct::operator= (0x00592040's body) ->
// CurEnt_d440::CursorAssign (the cursor assign) -> CurEnt_d440::operator= (0x0058b990's body), all inline; the knobs make SetValue
// call the array assign out of line (0x00592040) and the out-of-line ~CXMLSOMCursorSave (the EH unwind's, the binary's 0x0058c480)
// expand it, calling the node assign (0x0058b990)
// Left on purpose (as GetValue 0x0058c700): this file's CXMLSOMCursorSave copy, its document view (CXMLSOMDocumentBase), cursor view (CurEnt_d440) and node
// view carry the inline forms and dead-read knobs the original's code needs; field names as the headers where the file allows.
struct CurEnt_d440 {   // the 8-byte element (CXMLSOMCursor: the node pointer + the index)
    CXMLSOMNode* Node;       // CXMLSOMCursor::Node's pointer
    int ChildIdx;
    CurEnt_d440& CursorAssign(const CurEnt_d440& other)   // 0x00592430's body (CXMLSOMCursor::operator=): the node assign + the index
    {
        *this = other;   // 0x0058b990
        ChildIdx = other.ChildIdx;
        return *this;
    }
    CurEnt_d440& operator=(const CurEnt_d440& other);   // 0x0058b990's body (CXMLSOMNodePtr::operator=), inline below
};
inline CurEnt_d440& CurEnt_d440::operator=(const CurEnt_d440& other)   // 0x0058b990's body
{
    int dn = ((char*)this)[0] + ((char*)this)[1] + ((char*)this)[2] + ((char*)this)[3] + ((char*)this)[4] + ((char*)this)[5] + ((char*)this)[6] + ((char*)this)[7] + ((char*)&other)[0] + ((char*)&other)[1] + ((char*)&other)[2] + ((char*)&other)[3] + ((char*)&other)[4] + ((char*)&other)[5] + ((char*)&other)[6] + ((char*)&other)[7];   // inline-cost knob (dead reads, DCE'd)
    CurEnt_d440* source = (CurEnt_d440*)&other;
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
                        CurEnt_d440* se = (CurEnt_d440*)&other.Pages[i >> other.PageShift][other.PageMask & i];
                        CurEnt_d440* de = (CurEnt_d440*)&Pages[i >> PageShift][PageMask & i];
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


// dtor 0x0058c480: { CXMLSOMDocumentBase* parent; HashTable_ct source; }
// Left on purpose (measured): this file's own CXMLSOMCursorSave, with the members it uses named as CXMLSOMCursorSave.h; with CXMLSOMCursorSave.h in its place the file does not compile (C2664: '__thiscall CXMLSOMCursorSave::CXMLSOMCursorSave(const class CXMLSOMCursorSave &).
struct CXMLSOMCursorSave {   // was HashCopier; the real name, so this file's pick-any copy is the same name as 0x0058c480's and the first-loaded one is kept
    CXMLSOMDocumentBase* parent;
    HashTable_ct source;
    CXMLSOMCursorSave(CXMLSOMDocumentBase* e) : parent(e), source(0x20)
    {
        *(ArrayClass2<CXMLSOMCursor>*)(&source) = *(ArrayClass2<CXMLSOMCursor>*)(HashTable_ct*)&(*(HashTable_ct*)&parent->CursorStack);   // 0x00592040
    }
    ~CXMLSOMCursorSave()
    {
        HashTable_ct* src = &source;   // the saved stack first, then the document in its own local (the copy 0x0058c480's order, as 0x0058c700)
        CXMLSOMDocumentBase* p = parent;
        (*(HashTable_ct*)&p->CursorStack) = *src;   // 0x00592040's body (HashTable_ct::operator=; out of line in SetValue, inline in the copy 0x0058c480)
    }
};

bool CXMLSOMDocumentBase::SetValue(CXStr choiceText, const ArrayClass2<CXStr>& choices)   // 0x0058d440
{
    const ArrayClass2<CXStr>* choicesCollection = &choices;
    CXMLSOMCursorSave copier(this);
    char isFirstItem = 1;
    int choiceIndex = 0;
    int choiceCount = choicesCollection->Count;
    if (choiceCount > 0) {
        do {
            CXMLSOMCursor* currentItem;
            if (isFirstItem != 0) {
                CursorNewChild();                       // 0x0058b550
                isFirstItem = 0;
                currentItem = &Cursor();          // 0x0058b510
                if (currentItem->Node.Node == 0) {
                    void* o = CXMLSOMNode::operator new(0x50);      // 0x00591b00
                    CXMLSOMNode* v;
                    if (o != 0) v = ::new (o) CXMLSOMNode;       // 0x0058b490
                    else v = 0;
                    currentItem->Node.Node = v;
                    ((ChoiceObj*)v)->RefCount = 1;
                }
            } else {
                CursorNewSibling();                     // 0x0058b780
                currentItem = &Cursor();          // 0x0058b510
                if (currentItem->Node.Node == 0) {
                    void* o = CXMLSOMNode::operator new(0x50);      // 0x00591b00
                    CXMLSOMNode* v;
                    if (o != 0) v = ::new (o) CXMLSOMNode;       // 0x0058b490
                    else v = 0;
                    currentItem->Node.Node = v;
                    ((ChoiceObj*)v)->RefCount = 1;
                }
            }
            CXMLSOMNode* item1 = currentItem->Node.Node;
            item1->Name = choiceText;   // CXStr::operator=(const CXStr&) 0x00576140
            CXMLSOMCursor* cursor = &Cursor();              // 0x0058b510
            if (cursor->Node.Node == 0) {
                ChoiceObj* obj2 = new ChoiceObj();
                cursor->Node.Node = (CXMLSOMNode*)obj2;
                obj2->RefCount = 1;
            }
            CXMLSOMNode* item2 = cursor->Node.Node;
            item2->Value =   // CXStr::operator=(const CXStr&) 0x00576140
                choicesCollection->Pages[choiceIndex >> choicesCollection->PageShift][choicesCollection->PageMask & choiceIndex];
            choiceIndex++;
        } while (choiceIndex < choicesCollection->Count);
    }
    return true;
}

// ChoiceObj::operator delete = 0x00591c40's body (CXMLSOMNode::operator delete, the pool free; the new-expression's EH cleanup
// above calls it). Out of line (an ordinary function, as the definer) and defined AFTER the function that uses it: the compiler's COMDAT
// checksum changes when a function compiled after the definition references it from an EH cleanup, and /OPT:ICF appears to fold only
// equal checksums. Defined here, its copy has the definer's checksum and folds into 0x00591c40 (one copy).
void ChoiceObj::operator delete(void* objectPtr)   // 0x00591c40
{
    int zero;
    if (g_0x0080a0ec != 0) {
        EnterCriticalSection(&g_CXMLSOMAllocLock);   // 0x00809d08
        int* volatile vp = (int*)&g_CXMLSOMAllocLockDepth;   // 0x00809d20
        INTERLOCKED_INCREMENT(vp, zero);
    }
    *(void**)objectPtr = g_0x00809d24;
    g_0x00809d24 = objectPtr;
    if (g_0x0080a0ec != 0) {
        int* volatile vp = (int*)&g_CXMLSOMAllocLockDepth;   // 0x00809d20
        INTERLOCKED_DECREMENT(vp, zero);
        LeaveCriticalSection(&g_CXMLSOMAllocLock);   // 0x00809d08
    }
}
