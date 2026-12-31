#include "CXStr.h"   // first, before any optimize pragma: CXStr's out-of-line ~CXStr / copy ctor take the binary's /Os forms (CXStr checklist item 15)
// 0x0058c480 CXMLSOMCursorSave::~CXMLSOMCursorSave (Mac, MMOBUGS ~CXMLSOMCursorSave()): copies the saved cursor stack back into the
// document (ArrayClass2<CXMLSOMCursor>::operator= 0x00592040, inline) and frees the saved one; GetValue 0x0058c700 / 0x0058cec0, SetValue
// 0x0058d0e0 / 0x0058d440 and XMLProcessComposite 0x0058dc90 save the stack with a CXMLSOMCursorSave
// Left on purpose: this file declares its own CXMLSOMNode / CXMLSOMCursor / CXMLSOMCursorSave (the headers' names and
// field names): eqgame inlines ArrayClass2<CXMLSOMCursor>'s operator= 0x00592040 and destructor 0x005922d0 here and the cursor / node
// destructors inside them (0x0040218e / 0x004023da), which the shared headers declare out of line
#pragma optimize("t", on)

struct HashEntry_ct {
    int Node;
    int ChildIdx;
};

// The page entries (8 B, destructor 0x0040218e -> 0x004023b4: ref-count release that runs the target's destructor
// 0x004023da) with INLINE destructors: `delete[] page` inlines the vector-deleting destructor and the target's 4
// member states come along, as eqgame's unwind entries show. Copies of the definers 0x004023b4 / 0x004023da.
// Left on purpose (measured): on ArrayClass2.h (Reset inline) this object defines its own Reset for CXMLSOMAttribute /
// CXMLSOMNodePtr (called out of line here) and ~CXMLSOMNode is 256 bytes instead of 176.
template <class T> class ArrayClass2 {   // this file's view of ArrayClass2.h (its members as declared there)
public:
    void Reset();
    void Assure(int count);
};
class CXMLSOMAttribute;
class CXMLSOMNodePtr {          // this file's view of CXMLSOMNodePtr.h
public:
    CXMLSOMNodePtr& operator=(const CXMLSOMNodePtr& other);  // 0x0058b990
};
#pragma optimize("", on)   // the two member-array dtors in the default (/Os) state: their out-of-line copies are then the 5-B jmp of eqgame's 0x00402460 / 0x00402465 (identical-code folded there), not 16-B /Ot sections
// Left on purpose: Collection1_res / Collection2_res are this file's own CXMLSOMNode's Attributes / Children (ArrayClass2<CXMLSOMAttribute> /
// ArrayClass2<CXMLSOMNodePtr>) as 0x1C-byte members whose dtors, in the default state, give eqgame's out-of-line
// 0x0040246a / 0x004024a4 (see the note above).
struct Collection1_res { char pad[28]; ~Collection1_res() { ((ArrayClass2<CXMLSOMAttribute>*)this)->Reset(); } };   // 0x0040246a
struct Collection2_res { char pad[28]; ~Collection2_res() { ((ArrayClass2<CXMLSOMNodePtr>*)this)->Reset(); } };   // 0x004024a4
#pragma optimize("t", on)
class CXMLSOMNode {             // this file's CXMLSOMNode (its dtor inline here as in the original), RefCount at +0x4c
public:
    static void __cdecl operator delete(void* p);           // 0x00591c40
    int NodeType;
    CXStr Name;
    CXStr Value;
    Collection1_res Attributes;
    Collection2_res Children;
    CXStr SourceFile;
    int SourceLine;
    int RefCount;                // +0x4c
    ~CXMLSOMNode() {}
};
// Left on purpose (measured): this file's own CXMLSOMCursor, with the members it uses named as CXMLSOMCursor.h; with CXMLSOMCursor.h in its place the file does not compile (C2011: 'CXMLSOMNodePtr': 'class' type redefinition).
class CXMLSOMCursor {           // this file's CXMLSOMCursor (8 B; its dtor 0x0040218e inline here as in the original)
public:
    CXMLSOMNode* Node;
    int ChildIdx;
    ~CXMLSOMCursor() {
        if (this->Node != 0) {
            this->Node->RefCount--;
            CXMLSOMNode* p = this->Node;
            if (p->RefCount <= 0 && p != 0) {
                p->~CXMLSOMNode();
                CXMLSOMNode::operator delete(p);   // 0x00591c40
            }
        }
    }
};

// Left on purpose: HashTable_ct is a local look-alike of ArrayClass2<CXMLSOMCursor> (the saved cursor stack) with its own
// dtor; on ArrayClass2.h this object defines its own Reset copies and ~CXMLSOMNode grows (the measured note above ArrayClass2).
struct HashTable_ct {
    int PageSize;
    int PageMask;
    int PageShift;
    HashEntry_ct** Pages;
    int Count;
    int PageCount;
    char Valid;

    ~HashTable_ct() {
        int j = 0;
        if (PageCount > 0) {
            do {
                CXMLSOMCursor* page = (CXMLSOMCursor*)Pages[j];
                if (page)
                    delete[] page;
                j++;
            } while (j < PageCount);
        }
        ::operator delete(Pages);  // 0x005c63b3
        Pages = 0;
        PageCount = 0;
        Count = 0;
    }
};

// Left on purpose (measured): Container_ct is CXMLSOMDocumentBase (the document (its cursor stack at +8)) in this file's own form; as CXMLSOMDocumentBase (its header's fields at
// the same offsets) the file does not compile (C2953: 'ArrayClass2' : template class has already been defined).
struct Container_ct {
    char pad[8];
    HashTable_ct CursorStack;   // +0x08
};

class CXMLSOMCursorSave {       // this file's CXMLSOMCursorSave (see above)
public:
    ~CXMLSOMCursorSave();                                   // 0x0058c480
    Container_ct* Document;     // +0x00 the document
    HashTable_ct SavedStack;    // +0x04 the saved stack
};
inline CXMLSOMCursorSave::~CXMLSOMCursorSave()   // 0x0058c480 (inline = pick-any, this member loads first so its copy is the one kept)
{
    int zero = 0;
    HashTable_ct* src = &SavedStack;
    Container_ct* p = Document;
    HashTable_ct* dest = &p->CursorStack;

    if (dest != src) {
        ((ArrayClass2<CXMLSOMCursor>*)(dest))->Assure(0);              // 0x00592130
        if (dest->Pages != 0) {
            dest->Count = 0;
        }
        if (src->Count != 0) {
            ((ArrayClass2<CXMLSOMCursor>*)(dest))->Assure(src->Count);     // 0x00592130
            if (dest->Valid && src->Count > 0) {
                int i = 0;
                do {
                    HashEntry_ct* src_el = &src->Pages[i >> src->PageShift][src->PageMask & i];
                    HashEntry_ct* dst_el = &dest->Pages[i >> dest->PageShift][dest->PageMask & i];
                    *(CXMLSOMNodePtr*)dst_el = *(CXMLSOMNodePtr*)src_el;          // 0x0058b990
                    dst_el->ChildIdx = src_el->ChildIdx;
                    i++;
                } while (i < src->Count);
            }
            dest->Count = src->Count;
        }
    }
}
#pragma inline_depth(0)
void tu_context_0058c480(CXMLSOMCursorSave* p) { p->CXMLSOMCursorSave::~CXMLSOMCursorSave(); }   // qualified, so VC6 calls ??1 directly and emits no ??_GCXMLSOMCursorSave (it was the /INCLUDE key: +32 B)    // makes VC6 compile the inline dtor out of line in this file (unreferenced; kept only as this member's /INCLUDE key)
#pragma inline_depth()
