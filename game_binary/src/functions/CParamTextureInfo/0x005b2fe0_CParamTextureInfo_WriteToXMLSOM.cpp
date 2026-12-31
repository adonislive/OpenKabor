class CXMLSOMDocument;   // the virtual document parameter (CXMLData.h)
#include "CParamClass.h"
#include "CParamSize.h"   // the +0x20 member
#include "CXMLSOMCursor.h"   // the real class
#include "CXMLSOMNodePtr.h"   // the real class
// 0x005b2fe0 CParamTextureInfo::WriteToXMLSOM (Mac, MMOBUGS EQClasses.h:3599): writes the CParamClass part
// (CParamClass::WriteToXMLSOM 0x005b2660); then, with the document's cursor stack saved in SavedCursors (the guard; copied back at scope
// end, its dtor's out-of-line copy 0x005b2ef0), adds a child node named "Size" (CursorNewChild 0x0058b550) and writes Size into it
// (CParamSize::WriteToXMLSOM 0x005b2b30); returns true
// Left on purpose (measured): a local declaration of ArrayClass2.h's template; on ArrayClass2.h
// WriteToXMLSOM compiles to 544 bytes instead of 512 (the header's inline page-size init in place of the call to 0x00592840).
template <class T> class ArrayClass2 {   // definer's declaration (ArrayClass2.h; ?Assure@?$ArrayClass2@VCXMLSOMCursor@@@@QAEXH@Z)
public:
    void Assure(int count);   // <CXMLSOMCursor>: 0x00592130
    void Init(int pageSize);   // <CXStr>: the compiler-generated copy 0x00592840 (compiler_generated.txt; defined by 0x005ad890's object)
};
// Left on purpose: this file's own CXMLSOMDocumentBase, with CXMLSOMDocumentBase.h's first members (names and types) and the methods
// this file calls; the header includes ArrayClass2.h, which clashes with this file's measured local ArrayClass2 declaration (C2953).
class CXMLSOMDocumentBase {   // definers' declarations (CXMLSOMDocumentBase.h)
public:
    virtual ~CXMLSOMDocumentBase();                      // 0x0058e0b0 (vtable 0x005eadfc)
    CXMLSOMNodePtr             Root;                     // +0x04
    ArrayClass2<CXMLSOMCursor> CursorStack;              // +0x08
    CXMLSOMCursor& Cursor();   // 0x0058b510
    void CursorNewChild();     // 0x0058b550
};
// the document as CXMLSOMDocument.h declares it (vtable 0x005eb008), on this file's own CXMLSOMDocumentBase above
class CXMLSOMDocument : public CXMLSOMDocumentBase {
public:
    virtual ~CXMLSOMDocument();   // 0x00596a10
};
// Source shape: the guard's ctor takes &SavedCursors itself (not this)
class CXMLSOMAttribute;
class CXMLSOMNodePtr;
// Left on purpose: this file's own CXMLSOMNode, with CXMLSOMNode.h's members, names and types; CXMLSOMNode.h includes ArrayClass2.h,
// which clashes with this file's measured local ArrayClass2 declaration (C2953).
class CXMLSOMNode {   // the definer's class (CXMLSOMNode.h: ??2CXMLSOMNode@@SAPAXI@Z, its pool operator new 0x00591b00)
public:
    int                              NodeType;     // +0x00
    CXStr                            Name;         // +0x04
    CXStr                            Value;        // +0x08
    ArrayClass2<CXMLSOMAttribute>    Attributes;   // +0x0C
    ArrayClass2<CXMLSOMNodePtr>      Children;     // +0x28
    CXStr                            SourceFile;   // +0x44
    int                              SourceLine;   // +0x48
    int                              RefCount;     // +0x4C
    static void* __cdecl operator new(unsigned int size);   // 0x00591b00
    static void __cdecl operator delete(void* p);           // 0x00591c40
    ~CXMLSOMNode();                                         // 0x004023da
};

#pragma optimize("t", on)
#include "CXStr.h"
// Left on purpose: CollElem is this file's form of CXMLSOMCursor (the node pointer + the index) for its own local declarations (see the file's notes),
// with the assignment bodies (and their dead-read knobs) this function's code expands inline.
struct CollElem {
    int Node;
    int ChildIdx;
    CollElem& CursorAssign(const CollElem& other)   // 0x00592430's body (CXMLSOMCursor::operator=): the node assign + the index
    {
        *(CXMLSOMNodePtr*)this = *(const CXMLSOMNodePtr*)&other;   // 0x0058b990
        ChildIdx = other.ChildIdx;
        return *this;
    }
};
// ~CopyBackGuard = HashT::operator= -> CollElem::CursorAssign -> CollElem::operator=, all inline: the out-of-line
// ~CopyBackGuard inlines all three (the binary's 0x005b2ef0); in the main's expansion the knob below makes the last
// one a call (0x0058b990; the main's expansion is the last site in source order).
// Left on purpose (measured): the inline CXMLSOMNodePtr::operator= body (0x0058b990's) keeps its int locals (old / src: the node pointers, +0x4C their
// RefCount); on CXMLSOMNode* locals this object's code changes.
inline CXMLSOMNodePtr& CXMLSOMNodePtr::operator=(const CXMLSOMNodePtr& other)   // 0x0058b990 (the real member, inline in this file)
{
    CollElem* source = (CollElem*)&other;
    int dk = ((char*)this)[0] + ((char*)this)[1] + ((char*)this)[2] + ((char*)this)[3] + ((char*)this)[4] + ((char*)this)[5] + ((char*)this)[6] + ((char*)this)[7] + ((char*)this)[8] + ((char*)this)[9] + ((char*)this)[10] + ((char*)this)[11] + ((char*)this)[12] + ((char*)this)[13] + ((char*)this)[14] + ((char*)this)[15] + ((char*)this)[16] + ((char*)this)[17] + ((char*)this)[18] + ((char*)this)[19] + ((char*)this)[20] + ((char*)this)[21] + ((char*)this)[22] + ((char*)this)[23] + ((char*)this)[24] + ((char*)this)[25] + ((char*)this)[26] + ((char*)this)[27] + ((char*)this)[28] + ((char*)this)[29] + ((char*)this)[30] + ((char*)this)[31] + ((char*)this)[32] + ((char*)this)[33] + ((char*)this)[34] + ((char*)this)[35] + ((char*)this)[36] + ((char*)this)[37] + ((char*)this)[38] + ((char*)this)[39];   // inline-cost knob (dead reads, DCE'd)
    if ((CollElem*)this != source) {
        ((CXMLSOMNodePtr*)source)->Assure();   // 0x0058b250
        int old = ((CollElem*)this)->Node;
        int newObj = source->Node;
        if (old != newObj) {
            if (old) {
                int refcount = *(int*)(old + 0x4c);
                refcount--;
                // Left on purpose (measured): the node pointer's count through int (see the note above the function)
                *(int*)(old + 0x4c) = refcount;
                int obj2 = ((CollElem*)this)->Node;
                int rc = *(int*)(obj2 + 0x4c);
                if (rc <= 0 && obj2) {
                    ((CXMLSOMNode*)obj2)->~CXMLSOMNode();   // 0x004023da
                    CXMLSOMNode::operator delete((void*)obj2);   // 0x00591c40
                }
            }
            int src = source->Node;
            ((CollElem*)this)->Node = src;
            if (src) {
                (*(int*)(src + 0x4c))++;
            }
        }
    }
    return *this;
}

// Left on purpose (measured): HashT is this function's own form of its class's ArrayClass2<CXMLSOMCursor> member (the saved
// cursors), with the inline member bodies this function expands. Typed on ArrayClass2.h's template in its place (the element type kept, the
// fields renamed, its own members dropped for the header's), this file's code changes: its first code section is 416 bytes, not 512.
struct HashT {
    int PageSize;
    int PageMask;
    int PageShift;
    CollElem** Pages;
    int Count;
    int PageCount;
    char Valid;
    HashT() {}
    HashT(int n) { ((ArrayClass2<CXStr>*)this)->Init(n); }   // 0x00592840
    HashT& operator=(const HashT& other);   // 0x00592040's body (ArrayClass2<CXMLSOMCursor>::operator=), inline below
};
inline HashT& HashT::operator=(const HashT& other)   // 0x00592040's body
{
    HashT* d2 = this;
    HashT* s2 = (HashT*)&other;
    if (d2 != s2) {
        ((ArrayClass2<CXMLSOMCursor>*)(d2))->Assure(0);   // 0x00592130
        if (d2->Pages != 0)
            d2->Count = 0;
        if (s2->Count != 0) {
            ((ArrayClass2<CXMLSOMCursor>*)(d2))->Assure(s2->Count);   // 0x00592130
            if (d2->Valid != 0) {
                int i = 0;
                if (s2->Count > 0) {
                    do {
                        CollElem* se = &s2->Pages[i >> s2->PageShift][s2->PageMask & i];
                        int m = d2->PageMask;
                        CollElem* de = &d2->Pages[i >> d2->PageShift][m & i];
                        de->CursorAssign(*se);   // 0x00592430
                        i++;
                    } while (i < s2->Count);
                }
            }
            d2->Count = s2->Count;
        }
    }
    return *this;
}

// Left on purpose (measured): CXStrM is CXStr (a string) in this file's own form; as CXStr (its header's fields at
// the same offsets) this function's code changes.
// It also carries inline member bodies that this function's code expands.
struct CXStrM {
    int rep;
    CXStrM() { rep = 0; }
};

// Left on purpose (measured): Obj is CXMLSOMNode (a node) in this file's own form; as CXMLSOMNode (its header's fields at
// the same offsets) this function's code changes.
// It also carries inline member bodies that this function's code expands.
struct Obj {
    int NodeType;
    CXStrM Name;
    int Value;
    HashT Attributes;
    HashT Children;
    int SourceFile;
    int SourceLine;
    int RefCount;
    Obj() : Value(0), Attributes(0x20), Children(0x20)
    {
        SourceFile = 0;
        RefCount = 1;
        NodeType = 0;
        SourceLine = -1;
    }
    ~Obj();
    static void* operator new(unsigned int sz) { return CXMLSOMNode::operator new(sz); }   // 0x00591b00 (the definer, CXMLSOMNode's operator new)
};


// Left on purpose: CopyBackGuard is this function's local copy of the XML cursor-stack copy guard (its ctor and dtor copy the class's
// ArrayClass2<CXMLSOMCursor> and the document's +8 one both ways), not a view of ArrayClass2: it reaches the arrays through the
// labelled view HashT, in the written-out forms this function's code needs; the guard class belongs to the XML family.
struct CopyBackGuard {
    HashT* dst;
    CXMLSOMDocumentBase*   base;
    CopyBackGuard(HashT* d, CXMLSOMDocumentBase* s) : dst(d), base(s)
    {
        HashT* srcB = (HashT*)&s->CursorStack;
        if (d != srcB) {
            ((ArrayClass2<CXMLSOMCursor>*)(d))->Assure(0);   // 0x00592130
            if (d->Pages != 0) d->Count = 0;
            if (srcB->Count != 0) {
                ((ArrayClass2<CXMLSOMCursor>*)(d))->Assure(srcB->Count);   // 0x00592130
                if (d->Valid) {
                    int i = 0;
                    while (i < srcB->Count) {
                        ((CXMLSOMCursor*)(&d->Pages[i >> d->PageShift][d->PageMask & i]))->operator=(*(CXMLSOMCursor*)(&srcB->Pages[i >> srcB->PageShift][srcB->PageMask & i]));   // 0x00592430
                        ++i;
                    }
                }
                d->Count = srcB->Count;
            }
        }
    }
    ~CopyBackGuard()
    {
        (*(HashT*)&base->CursorStack) = *dst;   // 0x00592040's body inline (the binary's 0x005b2ef0)
    }
};

// Left on purpose: this file keeps its own declaration of CParamTextureInfo: it keeps its own ArrayClass2 declaration and
// its saved cursors are HashT (see their notes), which CParamTextureInfo.h's members need. Member names as CParamTextureInfo.h.
struct CParamTextureInfo : CParamClass {
    CParamSize Size;            // +0x20
    HashT SavedCursors;         // +0x44
    virtual bool WriteToXMLSOM(CXMLSOMDocument&);   // 0x005b2fe0 slot 5
};

bool CParamTextureInfo::WriteToXMLSOM(CXMLSOMDocument& src)   // 0x005b2fe0
{
    this->CParamClass::WriteToXMLSOM(src);   // 0x005b2660 (the base-class member, called directly)

    CopyBackGuard guard(&SavedCursors, &src);

    src.CursorNewChild();   // 0x0058b550
    CXMLSOMCursor* entry = &src.Cursor();   // 0x0058b510 (definer returns CXMLSOMCursor&)
    if ((Obj*)entry->Node.Node == 0) {
        Obj* obj = new Obj();
        entry->Node.Node = (CXMLSOMNode*)obj;
        obj->RefCount = 1;
    }

    Obj* o = (Obj*)entry->Node.Node;
    ((CXStr*)(&o->Name))->operator=((const char*)"Size");  // 0x00576190; 0x0062ba70
    Size.WriteToXMLSOM(src);   // CParamSize::WriteToXMLSOM 0x005b2b30

    return true;
}
