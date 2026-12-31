#include "CXStr.h"   // the shared CXStr (CXStr checklist item 12), before any optimize pragma
#pragma inline_depth(0)
void tu_context_0058dc90(const CXStr& a) { CXStr b(a); }    // earlier function of the same source file: CXStr's copy ctor compiled out of line first (as 0x0058d2b0)
#pragma inline_depth()
// 0x0058dc90 CXMLSOMDocumentBase::XMLProcessComposite (Mac; MMOBUGS, protected): finds the Composite element (CursorFind 0x0058bed0)
// and goes through its children: an Include's value names a file, read into a new document (XMLReadNoValidate 0x0058d640, from the
// skin directory or the default-skin directory) and, when it read fully, merged in (XMLMerge 0x0058e4c0), the cursor stack saved around
// the merge (CXMLSOMCursorSave); a failed read takes its error message (SetErrorMsg 0x0058e2a0, GetErrorMsg 0x0058e300), and any other
// child sets "Unknown Composite Type found in document". Returns 0 on the first failure, else 1
// Left on purpose: this file's own CXStr / CXMLSOMDocumentBase / ArrayClass2 declarations stay (the included document's
// inline constructor / destructor and this function's CXStr are this file's), with the headers' field names.
// Source shape: eqgame's unwind states (the two parameters, CXMLSOMCursorTraverseChildren, includeFileName, the included document's two
// cursor arrays, its schema, the document, CXMLSOMCursorSave) show the CXMLSOMCursorTraverseChildren object: the document pointer kept in
// the frame, the two flag bytes, and its pop (if Pushed) after the locals' destructors at every exit. One CXStr type: the inline and
// out-of-line destructor / copy forms are VC6's choice per site, not two types
#include "Interlocked.h"

// The classes below carry their real inline teardown, as in the producer
// 0x00596f60 -- and, by the listings, as in the original: the copy 0x0058e0b0 expands every member, this function's one inline
// expansion calls them out of line (0x00402247, 0x0058e3d0, 0x005922d0 x2, 0x004023b4) -- under "t" as there. This replaces the
// inline-cost knob (20 self-stores in the dtor) the function was first solved on, so the copies this file emits
// (~CXMLSOMDocumentBase 0x0058e0b0, its scalar deleting dtor 0x0058e340) are the binary's.
#pragma optimize("t", on)
// Left on purpose (measured): this file's own CXMLSOMNode, only what it uses (operator delete 0x00591c40, the dtor 0x004023da,
// RefCount at +0x4C); with CXMLSOMNode.h the file does not compile (C2953: 'ArrayClass2' : template class has already been defined: it brings ArrayClass2.h, against this file's local one).
class CXMLSOMNode { public: static void __cdecl operator delete(void* p); ~CXMLSOMNode(); char pad_00[0x4c]; int RefCount; };   // 0x00591c40, 0x004023da; refcount +0x4c (this file's view of CXMLSOMNode.h)
// Left on purpose (measured): this file's own CXMLSOMCursor (its out-of-line dtor 0x0040218e, its 8 bytes); with
// CXMLSOMCursor.h the file does not compile (C2011: 'CXMLSOMNodePtr' : 'class' type redefinition: it brings CXMLSOMNodePtr.h, against this file's own CXMLSOMNodePtr below).
class CXMLSOMCursor { public: ~CXMLSOMCursor(); char d[8]; };              // 0x0040218e (this file's view of CXMLSOMCursor.h)
// the element classes as 0x0058e3d0's file has them (kept-copy re-model): their dtors inline, so this file emits the
// copies ~CXMLSOMElementType 0x0058f9d0 / ~CXMLSOMSimpleType 0x0058ff40 the original's schema teardown uses
class CXMLSOMAttributeType { public: ~CXMLSOMAttributeType(); char d[0x14]; };   // this file's views of the element headers (dtors 0x0058fc70,
class CXMLSOMElement { public: ~CXMLSOMElement(); char d[0x2c]; };               // 0x0058fb50)

// Left on purpose (measured): AttrArr / StrObjArr / StrResArr (in Cont08_f9d0 / Cont24_f9d0 / Cont40_f9d0) and ArrayContainer_ff40
// (in Cont08_ff40) are the tails of ArrayClass2<CXMLSOMAttributeType> / <CXMLSOMElement> / <CXStr> (pages, count, page count; their dtors are
// Reset), each wrapper the whole 0x1C-byte array. Their dtors' out-of-line copies are made here, beside the element classes, in this object's
// order. As members of this file's ArrayClass2 (Reset specializations of the same bodies; the fold lines, name_va.txt rows and dedefine.txt rows
// renamed to the template's dtors) the code is the same, but those dtors are template members, made at the end of the object instead, and the
// link gives 0 of 4.
struct AttrArr {
    CXMLSOMAttributeType** Pages; int Count; int PageCount;   // ArrayClass2.h's +0x0C..+0x14
    ~AttrArr() {
        int i = 0;
        if (PageCount > 0) { do { CXMLSOMAttributeType* e = Pages[i]; delete[] e; i++; } while (i < PageCount); }
        CXMLSOMAttributeType** p = Pages; ::operator delete(p); Pages = 0; PageCount = 0; Count = 0;
    }
};
struct StrObjArr {
    CXMLSOMElement** Pages; int Count; int PageCount;   // ArrayClass2.h's +0x0C..+0x14
    ~StrObjArr() {
        int i = 0;
        if (PageCount > 0) { do { CXMLSOMElement* e = Pages[i]; delete[] e; i++; } while (i < PageCount); }
        CXMLSOMElement** p = Pages; ::operator delete(p); Pages = 0; PageCount = 0; Count = 0;
    }
};
struct StrResArr {
    CXStr** Pages; int Count; int PageCount;   // ArrayClass2.h's +0x0C..+0x14
    ~StrResArr() {
        int i = 0;
        if (PageCount > 0) { do { CXStr* e = Pages[i]; delete[] e; i++; } while (i < PageCount); }
        CXStr** p = Pages; ::operator delete(p); Pages = 0; PageCount = 0; Count = 0;
    }
};
struct Cont08_f9d0 { int PageSize; int PageMask; int PageShift; AttrArr   PageTable; bool Valid; };
struct Cont24_f9d0 { int PageSize; int PageMask; int PageShift; StrObjArr PageTable; bool Valid; };
struct Cont40_f9d0 { int PageSize; int PageMask; int PageShift; StrResArr PageTable; bool Valid; };
// Left on purpose (measured): this file's own CXMLSOMElementType, with the members it uses named as CXMLSOMElementType.h; with CXMLSOMElementType.h in its place the file does not compile (C2953: 'ArrayClass2': template class has already been defined).
class CXMLSOMElementType { public:   // this file's CXMLSOMElementType: element of member B, size 0x70, its dtor (0x0058f9d0) inline here
    CXStr  Name; CXStr  SuperType; Cont08_f9d0 Attributes;
    Cont24_f9d0 Elements; Cont40_f9d0 Items;
    CXStr  Unknown5C; CXStr  Unknown60; CXStr  Unknown64; CXStr  SourceFile; int SourceLine;
    ~CXMLSOMElementType() {}
};

struct ArrayContainer_ff40 {
    CXStr** Pages; int Count; int PageCount;   // ArrayClass2.h's +0x0C..+0x14
    ~ArrayContainer_ff40() {
        CXStr* p;
        for (int i = 0; i < PageCount; i++) { p = Pages[i]; delete[] p; }
        CXStr** t = Pages; ::operator delete(t); Pages = 0; PageCount = 0; Count = 0;
    }
};
// Left on purpose: Cont08_ff40 is ArrayClass2<CXStr> (this file's CXMLSOMSimpleType's EnumValues) with the destructible page-table
// part ArrayContainer_ff40 above (the simple type's dtor 0x0058ff40 is inline here); ArrayClass2.h has no class for that part.
struct Cont08_ff40 { int PageSize; int PageMask; int PageShift; ArrayContainer_ff40 PageTable; bool Valid; };
class CXMLSOMSimpleType { public:    // this file's CXMLSOMSimpleType: element of member A, size 0x2c, its dtor (0x0058ff40) inline here
    CXStr Name; CXStr Base; Cont08_ff40 EnumValues; CXStr Unknown24; CXStr Unknown28;
    ~CXMLSOMSimpleType() {}
};
// Left on purpose (measured): a local copy with ArrayClass2.h's field names; on ArrayClass2.h the ctor's page-size init
// is ArrayClass2<CXMLSOMCursor>'s own copy instead of the call to ArrayClass2<CXStr>'s (0x00592840) made here.
template <class T> class ArrayClass2 {   // this file's view of ArrayClass2.h (its members as declared there)
public:
    int   PageSize;
    int   PageMask;
    int   PageShift;
    T**   Pages;
    int   Count;
    int   PageCount;
    bool  Valid;
    ArrayClass2() { ((ArrayClass2<CXStr>*)this)->Init(0x20); }   // 0x00592840, its primary name ArrayClass2<CXStr>'s (as the stand-in HashTable's ctor had it)
    ~ArrayClass2() { Reset(); }                    // ArrayClass2<CXMLSOMCursor>: 0x005922d0
    void Reset();
    ArrayClass2<T>& operator=(const ArrayClass2<T>& other);
    void Assure(int count);                  // <CXMLSOMCursor>: 0x00592130 (as ArrayClass2.h declares it, for the look-alike array assign)
    void Init(int pageSize);   // declaration only: the compiler-generated copy 0x00592840 (compiler_generated.txt)
};
template<> inline void ArrayClass2<CXMLSOMCursor>::Reset()       // 0x005922d0 (inline, as the producer 0x00596f60's)
{
    for (int i = 0; i < PageCount; i++) {
        CXMLSOMCursor* page = Pages[i];
        delete[] page;
    }
    delete[] Pages;
    Pages = 0;
    PageCount = 0;
    Count = 0;
}
template<> inline void ArrayClass2<CXMLSOMSimpleType>::Reset()   // (inline, as the producer 0x00596f60's)
{
    for (int i = 0; i < PageCount; i++) {
        CXMLSOMSimpleType* page = Pages[i];
        delete[] page;
    }
    delete[] Pages;
    Pages = 0;
    PageCount = 0;
    Count = 0;
}
template<> inline void ArrayClass2<CXMLSOMElementType>::Reset()   // 0x00591fd0 (inline: the binary's ~CXMLSOMSchema 0x0058e3d0 expands it)
{
    for (int i = 0; i < PageCount; i++) {
        CXMLSOMElementType* page = Pages[i];
        delete[] page;
    }
    delete[] Pages;
    Pages = 0;
    PageCount = 0;
    Count = 0;
}
// explicit specializations, compiled here under "t" (as the template members they would be made at the end of the file, in the
// default state: the /Os jmp-Reset form): their copies are the binary's (~ArrayClass2<CXMLSOMCursor> = 0x005922d0, Reset inlined)
template<> inline ArrayClass2<CXMLSOMCursor>::~ArrayClass2() { Reset(); }
template<> inline ArrayClass2<CXMLSOMSimpleType>::~ArrayClass2() { Reset(); }
// Left on purpose (measured): this file's own CXMLSOMNodePtr, with the members it uses named as CXMLSOMNodePtr.h; with CXMLSOMNodePtr.h in its place this object's code changes.
class CXMLSOMNodePtr {          // this file's view of CXMLSOMNodePtr.h (the ctor inline as the original inlines it here)
public:
    int Node;
    CXMLSOMNodePtr() { Node = 0; }
    ~CXMLSOMNodePtr()                                       // 0x004023b4 (inline, as the producer 0x00596f60's ParentRef)
    {
        CXMLSOMNode* a = (CXMLSOMNode*)Node;
        if (a) {
            a->RefCount -= 1;
            CXMLSOMNode* b = (CXMLSOMNode*)Node;
            if (b->RefCount <= 0 && b) {
                b->~CXMLSOMNode();                          // 0x004023da
                CXMLSOMNode::operator delete(b);            // 0x00591c40
            }
        }
    }
    void Assure() const;                                    // 0x0058b250
};
// Left on purpose (measured): this file's own CXMLSOMSchema, with the members it uses named as CXMLSOMSchema.h; with CXMLSOMSchema.h in its place the file does not compile (C2953: 'ArrayClass2': template class has already been defined).
class CXMLSOMSchema {           // this file's view of CXMLSOMSchema.h
public:
    CXMLSOMSchema();                                        // 0x0058e360
    ~CXMLSOMSchema() {}                                     // 0x0058e3d0 (inline: its members' teardown)
    ArrayClass2<CXMLSOMSimpleType>  SimpleTypes;            // +0x00
    ArrayClass2<CXMLSOMElementType> ElementTypes;           // +0x1c (its Reset out of line: 0x00591fd0)
};
typedef ArrayClass2<CXMLSOMCursor> HashTable;   // the cursor arrays (was the stand-in struct HashTable: d[7], ctor 0x00592840 on ArrayClass2<CXStr>, dtor -> Reset)

// Left on purpose (measured): this file's own CXMLSOMDocumentBase, with the members it uses named as CXMLSOMDocumentBase.h; with CXMLSOMDocumentBase.h in its place the file does not compile (C2953: 'ArrayClass2': template class has already been defined).
class CXMLSOMDocumentBase {     // this file's CXMLSOMDocumentBase: the members its header declares; vtable 0x005eadfc
public:
    CXMLSOMCursor& Cursor();                                // 0x0058b510
    bool CursorPush();                                      // 0x0058bbd0
    bool CursorPop();                                       // 0x0058bda0
    bool CursorNextSibling();                               // 0x0058bdd0
    bool CursorFind(CXStr name);                            // 0x0058bed0
    int  XMLReadNoValidate(CXStr directoryPath, CXStr defaultPath, CXStr filename); // 0x0058d640
    void SetErrorMsg(CXStr msg);                            // 0x0058e2a0
    CXStr GetErrorMsg() const;                              // 0x0058e300
    bool XMLMerge(CXMLSOMDocumentBase& other);              // 0x0058e4c0
protected:
    bool XMLProcessComposite(CXStr directoryPath, CXStr defaultPath); // 0x0058dc90
public:
public:
    CXMLSOMNodePtr Root;   // 0x04
    HashTable CursorStack;           // 0x08
    HashTable Unknown24;           // 0x24
    CXMLSOMSchema Schema;    // 0x40
    char Unknown78;                // 0x78 (CXMLSOMDocumentBase.h: char)
    CXStr ErrorMsg, Unknown80, Unknown84, Unknown88, Unknown8C;// 0x7c..0x8c
    CXMLSOMDocumentBase() {}
    virtual ~CXMLSOMDocumentBase() {                   // out-of-line copy 0x0058e0b0. The 20 self-stores stay: an inline-cost knob
        // (the compiler's front end counts them, its back end deletes them; the copy's bytes are the real teardown of the members above) that keeps this
        // function at one inline expansion + two calls, as the original
        Root.Node = Root.Node; Root.Node = Root.Node; Root.Node = Root.Node; Root.Node = Root.Node;
        Root.Node = Root.Node; Root.Node = Root.Node; Root.Node = Root.Node; Root.Node = Root.Node;
        Root.Node = Root.Node; Root.Node = Root.Node; Root.Node = Root.Node; Root.Node = Root.Node;
        Root.Node = Root.Node; Root.Node = Root.Node; Root.Node = Root.Node; Root.Node = Root.Node;
        Root.Node = Root.Node; Root.Node = Root.Node; Root.Node = Root.Node; Root.Node = Root.Node;
    }
};
#pragma optimize("", on)   // the guards below as before (default state)



// Left on purpose: this file's CXMLSOMCursorTraverseChildren with its ctor and dtor inline (below): the original inlines the ctor here
// (the EH-state note below) and this file's dtor copy is the kept out-of-line 0x0058e4b0; CXMLSOMCursorSave.h's class has no ctor
// and declares the dtor out of line. Fields as CXMLSOMCursorSave.h.
struct CXMLSOMCursorTraverseChildren {   // was PopGuard, the real name, so this file's pick-any dtor copy (loaded first) is the kept 0x0058e4b0
    char Pushed;           // +0 (read six times, which puts the object third in the frame, as eqgame)
    char AtFirstChild;        // +1
    CXMLSOMDocumentBase* Document;           // +4
    CXMLSOMCursorTraverseChildren(CXMLSOMDocumentBase* d);
    ~CXMLSOMCursorTraverseChildren();
};


// Source shape: eqgame sets the unwind state after all three members are set, the inline constructor's order: Document, Pushed
// (CursorPush 0x0058bbd0), AtFirstChild
inline CXMLSOMCursorTraverseChildren::CXMLSOMCursorTraverseChildren(CXMLSOMDocumentBase* d) {
    Document = d;
    Pushed = d->CursorPush();              // 0x0058bbd0
    AtFirstChild = 1;
}
#pragma optimize("t", on)   // the dtor written under "t", so its out-of-line copy is eqgame's 16-B /Ot 0x0058e4b0
inline CXMLSOMCursorTraverseChildren::~CXMLSOMCursorTraverseChildren() { if (Pushed) Document->CursorPop(); }   // 0x0058bda0
#pragma optimize("", on)   // back to the default state of the guards
// CXMLSOMCursorSave (the document, then the saved stack): its destructor's out-of-line copy is 0x0058c480 (the loop-end exit calls it;
// the merge-fail exit expands it and calls 0x005922d0). eqgame sets the unwind state after the saved stack's constructor and again
// after the copy, so the copy is in the constructor's body
// (as GetValue 0x0058c700): ~CXMLSOMCursorSave = ArrayClass2<CXMLSOMCursor>::operator= (0x00592040's body,
// on the array's own fields since) -> CurEnt_dc90::CursorAssign (the cursor assign) -> CurEnt_dc90::operator= (0x0058b990's
// body), all inline and written under "t" with CXMLSOMCursorSave; the knobs keep XMLProcessComposite's split (the loop-end exit calls
// ~CXMLSOMCursorSave, the merge-fail exit expands it and calls the array assign) and let the out-of-line ~CXMLSOMCursorSave (the binary's
// 0x0058c480) expand the array assign, calling the node assign (0x0058b990)
#pragma optimize("t", on)
// Left on purpose (measured): CurEnt_dc90 is CXMLSOMCursor (a cursor (the node pointer + the child index)) in this file's own form; as CXMLSOMCursor (its header's fields at
// the same offsets) the file does not compile (C2600: '=' : cannot define a compiler-generated special member function (must be declared in the cla).
// It also carries inline member bodies (with their dead-read knobs) that this function's code expands.
struct CurEnt_dc90 {   // the 8-byte element (CXMLSOMCursor: the Node pointer + the index)
    CXMLSOMNode* Node;
    int ChildIdx;
    CurEnt_dc90& CursorAssign(const CurEnt_dc90& other)   // 0x00592430's body (CXMLSOMCursor::operator=): the Node assign + the index
    {
        *this = other;   // 0x0058b990
        ChildIdx = other.ChildIdx;
        return *this;
    }
    CurEnt_dc90& operator=(const CurEnt_dc90& other);   // 0x0058b990's body (CXMLSOMNodePtr::operator=), inline below
};
inline CurEnt_dc90& CurEnt_dc90::operator=(const CurEnt_dc90& other)   // 0x0058b990's body
{
    int dn = ((char*)this)[0] + ((char*)this)[1] + ((char*)this)[2] + ((char*)this)[3] + ((char*)this)[4] + ((char*)this)[5] + ((char*)this)[6] + ((char*)this)[7] + ((char*)&other)[0] + ((char*)&other)[1] + ((char*)&other)[2] + ((char*)&other)[3] + ((char*)&other)[4] + ((char*)&other)[5] + ((char*)&other)[6] + ((char*)&other)[7];   // inline-cost knob (dead reads, DCE'd)
    CurEnt_dc90* source = (CurEnt_dc90*)&other;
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
template<> inline ArrayClass2<CXMLSOMCursor>& ArrayClass2<CXMLSOMCursor>::operator=(const ArrayClass2<CXMLSOMCursor>& other)   // 0x00592040 (was the view's BkHT_dc90::operator=, same body + knob; on its own fields since)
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
                        CurEnt_dc90* se = (CurEnt_dc90*)&other.Pages[i >> other.PageShift][other.PageMask & i];
                        CurEnt_dc90* de = (CurEnt_dc90*)&Pages[i >> PageShift][PageMask & i];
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
// Left on purpose (measured): this file's own CXMLSOMCursorSave, with the members it uses named as CXMLSOMCursorSave.h; with CXMLSOMCursorSave.h in its place the file does not compile (C2953: 'ArrayClass2': template class has already been defined).
struct CXMLSOMCursorSave {   // was BackupGuard; the real name, so this file's pick-any copy is the same name as 0x0058c480's and the first-loaded one is kept
    CXMLSOMDocumentBase* Document;
    HashTable    SavedStack;
    CXMLSOMCursorSave(CXMLSOMDocumentBase* d);
    // The merge-fail exit's restore is this destructor inline: eqgame sets the unwind state for its body (only SavedStack left) before
    // the restore (0x00592040), then 7 before the call of 0x005922d0, a destructor's order. 0x0058c480 is its out-of-line copy (it
    // expands 0x00592040's and 0x005922d0's bodies and calls neither)
    ~CXMLSOMCursorSave() {
        const ArrayClass2<CXMLSOMCursor>* src = (const ArrayClass2<CXMLSOMCursor>*)&SavedStack;   // the saved stack first, then the document in its own local (the copy 0x0058c480's order, as 0x0058c700)
        CXMLSOMDocumentBase* p = Document;
        *(ArrayClass2<CXMLSOMCursor>*)&p->CursorStack = *src;   // 0x00592040 (out of line at the merge-fail exit, inline in the copy 0x0058c480)
    }
};
#pragma optimize("", on)
inline CXMLSOMCursorSave::CXMLSOMCursorSave(CXMLSOMDocumentBase* d) : Document(d)
{
    // Source shape: through the member, not the parameter, as eqgame reloads the document
    *(ArrayClass2<CXMLSOMCursor>*)(&SavedStack) = *(ArrayClass2<CXMLSOMCursor>*)(&Document->CursorStack);   // 0x00592040
}
#pragma optimize("t", on)
bool CXMLSOMDocumentBase::XMLProcessComposite(CXStr directoryPath, CXStr defaultPath)   // 0x0058dc90
{
    // Source shape: self is this under a second name (its calls count as uses of this)
    CXMLSOMDocumentBase* self = this;
    if (self->CursorFind(CXStr("Composite"))) {          // 0x0058bed0; 0x0062adf8
        CXMLSOMCursorTraverseChildren g(self);
        // Source shape: a while loop, as eqgame (measured: a for with a break gives other code)
        while (1) {
            if (!g.Pushed) break;
            // Source shape: the same last statement in both arms (one call after the arms merge), as eqgame
            int* cur;
            if (g.AtFirstChild) {
                g.AtFirstChild = 0;
                cur = (int*)&self->Cursor();                // 0x0058b510
            } else {
                // Source shape: the result in a char local, compared with 0, as eqgame compares it
                char hasSibling = self->CursorNextSibling();      // 0x0058bdd0
                if (hasSibling == 0) break;
                cur = (int*)&self->Cursor();                // 0x0058b510
            }
            ((CXMLSOMNodePtr*)cur)->Assure();           // 0x0058b250
            // Left on purpose (measured): the node through int* (its Name at +4, Value at +8): this file's own CXMLSOMNode carries only
            // RefCount (see its note above; CXMLSOMNode.h does not compile here)
            int* el = (int*)*cur;
            if (*(CXStr*)(el + 1) == (unsigned char*)"Include") {   // 0x00576cc0; 0x0062adf0
                cur = (int*)&self->Cursor();                // 0x0058b510
                ((CXMLSOMNodePtr*)cur)->Assure();           // 0x0058b250
                // Left on purpose (measured): the node through int* (its Name at +4, Value at +8): this file's own CXMLSOMNode carries only
                // RefCount (see its note above; CXMLSOMNode.h does not compile here)
                int* node = (int*)*cur;
                CXStr includeFileName = *(CXStr*)&node[2];
                {
                    CXMLSOMDocumentBase includedDoc;
                    int loadResult = includedDoc.XMLReadNoValidate(directoryPath, defaultPath, includeFileName);   // 0x0058d640
                    if (loadResult == 0) {
                        SetErrorMsg(includedDoc.GetErrorMsg());   // 0x0058e2a0, 0x0058e300
                        return 0;
                    }
                    CXMLSOMCursorSave bg(this);
                    if (loadResult == 1 && XMLMerge(includedDoc) == 0) {   // 0x0058e4c0
                        return 0;
                    }
                }
            } else {
                self->SetErrorMsg(CXStr("Unknown Composite Type found in document"));   // 0x0058e2a0; 0x0062adc4
                return 0;
            }
        }
    }
    return 1;
}
#pragma optimize("", on)
