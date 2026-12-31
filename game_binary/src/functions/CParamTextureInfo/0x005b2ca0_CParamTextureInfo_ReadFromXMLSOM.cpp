class CXMLSOMDocument;   // the virtual document parameter (CXMLData.h)
#include "CParamClass.h"
#include "CParamSize.h"   // the +0x20 member
// 0x005b2ca0 CParamTextureInfo::ReadFromXMLSOM (Mac, MMOBUGS EQClasses.h:3598): reads the CParamClass part
// (CParamClass::ReadFromXMLSOM 0x005b2620); then, with the document's cursor stack saved in SavedCursors (the guard; copied back at scope
// end, its dtor's out-of-line copy 0x005b2ef0), steps through the child nodes (CursorPush 0x0058bbd0, CursorNextSibling 0x0058bdd0) and
// reads the first element named "Size" into Size (CParamSize::ReadFromXMLSOM 0x005b2ae0); returns true

#pragma optimize("t", on)

// Left on purpose (measured): this file's own CXMLSOMNode, with the members it uses named as CXMLSOMNode.h; with CXMLSOMNode.h in its place the file does not compile (C2953: 'ArrayClass2': template class has already been defined).
class CXMLSOMNode {   // the definer's class (CXMLSOMNode.h: ??2CXMLSOMNode@@SAPAXI@Z, its pool operator new 0x00591b00)
public:
    static void* __cdecl operator new(unsigned int size);   // 0x00591b00
    int NodeType;   // +0x00
    char rest_04[0x4c - 4];   // +0x04..+0x4B Name .. SourceLine (not read here)
    int RefCount;                                     // +0x4c (0x50 bytes total)
    CXMLSOMNode();                               // 0x0058b490 (??0CXMLSOMNode@@QAE@XZ)
    ~CXMLSOMNode();                              // 0x004023da
    static void __cdecl operator delete(void* p);   // 0x00591c40
};

#include "CXStr.h"
#include "CXMLSOMCursor.h"   // the real class
#include "CXMLSOMNodePtr.h"   // the real class
class CXMLSOMAttribute;   // the element type of Element's +0x0c array
// Left on purpose (measured): a local declaration of ArrayClass2.h's template; on ArrayClass2.h
// ReadFromXMLSOM compiles to 624 bytes instead of 592.
template <class T> class ArrayClass2 {   // definers' declarations (ArrayClass2.h; Assure / GetElementRefIdx of <CXMLSOMCursor>)
public:
    char pad[0x1c];   // the 0x1c-byte layout, for Element's +0x0c member
    ArrayClass2(int cap) { ((ArrayClass2<CXStr>*)this)->Init(cap); }   // 0x00592840, as HashTable(int)
    ~ArrayClass2();   // <CXMLSOMAttribute>: 0x00402460 (the original's unwind state 5)
    void Assure(int count);   // <CXMLSOMCursor>: 0x00592130
    T& GetElementRefIdx(int index) const;   // <CXMLSOMCursor>: 0x00592490
    void Init(int pageSize);   // <CXStr>: the compiler-generated copy 0x00592840 (compiler_generated.txt; defined by 0x005ad890's object)
};
// Left on purpose: a local look-alike of ArrayClass2 (its 0x1C bytes) with this function's own construction / copy forms;
// ArrayClass2.h's ctor, Reset and operator= are inline, and on it the sibling files tried change their code
// (XMLMerge 0x0058e4c0, the CParam ReadFromXMLSOM / WriteToXMLSOM files 0x005b8160 / 0x005b8450 / 0x005b2ca0 / 0x005b2fe0: measured).
struct HashTable {
    char pad[0x1c];
    HashTable(int cap);                          // inline, defined after this file's ArrayClass2 view below (0x00592840)
    ~HashTable();                                // dtor -> EH states 4/5 for ht1/ht2 partial ctor
};

// Left on purpose (measured): Element is CXMLSOMNode (a node) in this file's own form; as CXMLSOMNode (its header's fields at
// the same offsets) the file does not compile (C2039: 'Name' : is not a member of 'CXMLSOMNode');
// this file declares its own CXMLSOMNode (see its note), which does not carry the fields this view reaches.
// It also carries inline member bodies that this function's code expands.
struct Element {
    int NodeType;     // +0x00
    CXStr Name;  // +0x04
    CXStr Value;  // +0x08
    ArrayClass2<CXMLSOMAttribute> Attributes;  // +0x0c: the real ArrayClass2<CXMLSOMAttribute> (its unwind calls ~ArrayClass2<CXMLSOMAttribute> 0x00402460, as the original's)
    HashTable Children;  // +0x28
    int SourceFile;    // +0x44
    int SourceLine;    // +0x48
    int RefCount;    // +0x4c
    void* operator new(unsigned int sz) { return CXMLSOMNode::operator new(sz); }   // 0x00591b00 (the definer, CXMLSOMNode::operator new)
    Element() : Attributes(0x20), Children(0x20)
    {
        SourceFile = 0;
        RefCount = 1;
        NodeType = 0;
        SourceLine = -1;
    }
};



inline HashTable::HashTable(int cap) { ((ArrayClass2<CXStr>*)this)->Init(cap); }   // 0x00592840
// Left on purpose: this file's own CXMLSOMDocumentBase, with CXMLSOMDocumentBase.h's first members (names and types) and the methods
// this file calls; the header includes ArrayClass2.h, which clashes with this file's measured local ArrayClass2 declaration (C2953).
class CXMLSOMDocumentBase {   // definers' declarations (CXMLSOMDocumentBase.h)
public:
    virtual ~CXMLSOMDocumentBase();                      // 0x0058e0b0 (vtable 0x005eadfc)
    CXMLSOMNodePtr             Root;                     // +0x04
    ArrayClass2<CXMLSOMCursor> CursorStack;              // +0x08
    CXMLSOMCursor& Cursor();     // 0x0058b510
    bool CursorPush();           // 0x0058bbd0
    bool CursorNextSibling();    // 0x0058bdd0
};
// the document as CXMLSOMDocument.h declares it (vtable 0x005eb008), on this file's own CXMLSOMDocumentBase above
class CXMLSOMDocument : public CXMLSOMDocumentBase {
public:
    virtual ~CXMLSOMDocument();   // 0x00596a10
};
// Left on purpose (measured): HashTable2 is this function's own form of its class's ArrayClass2<CXMLSOMCursor> member (the saved
// cursors), with the inline member bodies this function expands. Typed on ArrayClass2.h's template in its place (the element type kept, the
// fields renamed, its own members dropped for the header's), this file's code changes: its first code section is 512 bytes, not 592.
struct HashTable2 {
    int PageSize;            // +0x00
    unsigned int PageMask; // +0x04
    int PageShift;         // +0x08
    CXMLSOMCursor** Pages;     // +0x0c
    int Count;         // +0x10
    int PageCount;           // +0x14
    char Valid;         // +0x18
    HashTable2& operator=(const HashTable2& other);   // 0x00592040's body (ArrayClass2<CXMLSOMCursor>::operator=), inline below
};

struct CopyObj {
    CopyObj& operator=(const CopyObj& other);   // 0x00592430's body (CXMLSOMCursor::operator=), inline below
};

// Left on purpose: ObjRef is this file's form of CXMLSOMCursor (the node pointer + the index) for its own local declarations (see the file's notes),
// with the assignment bodies (and their dead-read knobs) this function's code expands inline.
struct ObjRef {
    int Node;
    int ChildIdx;
};
// ~Guard = HashTable2::operator= -> CopyObj::operator= -> CXMLSOMNodePtr::operator=, all inline: the out-of-line ~Guard
// inlines all three (the binary's 0x005b2ef0); in the main's expansion the knob below makes the last one a call
// (0x0058b990; the main's expansion is the last site in source order).
inline CXMLSOMNodePtr& CXMLSOMNodePtr::operator=(const CXMLSOMNodePtr& other)   // 0x0058b990 (the real member, inline in this file)
{
    const CXMLSOMNodePtr* source = &other;
    int dk = ((char*)this)[0] + ((char*)this)[1] + ((char*)this)[2] + ((char*)this)[3] + ((char*)this)[4] + ((char*)this)[5] + ((char*)this)[6] + ((char*)this)[7] + ((char*)this)[8] + ((char*)this)[9] + ((char*)this)[10] + ((char*)this)[11] + ((char*)this)[12] + ((char*)this)[13] + ((char*)this)[14] + ((char*)this)[15] + ((char*)this)[16] + ((char*)this)[17] + ((char*)this)[18] + ((char*)this)[19] + ((char*)this)[20] + ((char*)this)[21] + ((char*)this)[22] + ((char*)this)[23];   // inline-cost knob (dead reads, DCE'd)
    if (this != source) {
        source->Assure();   // 0x0058b250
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
inline CopyObj& CopyObj::operator=(const CopyObj& other)   // 0x00592430's body
{
    *(CXMLSOMNodePtr*)this = *(const CXMLSOMNodePtr*)&other;   // 0x0058b990
    ((ObjRef*)this)->ChildIdx = ((ObjRef*)&other)->ChildIdx;
    return *this;
}
inline HashTable2& HashTable2::operator=(const HashTable2& other)   // 0x00592040's body
{
    HashTable2* s = this;
    HashTable2* destH = (HashTable2*)&other;
    if (s != destH) {
        ((ArrayClass2<CXMLSOMCursor>*)(s))->Assure(0);   // 0x00592130
        if (s->Pages != 0)
            s->Count = 0;
        if (destH->Count != 0) {
            ((ArrayClass2<CXMLSOMCursor>*)(s))->Assure(destH->Count);   // 0x00592130
            if (s->Valid != 0) {
                int copyIndex = 0;
                if (destH->Count > 0) {
                    do {
                        CXMLSOMCursor* cursor = &destH->Pages[copyIndex >> destH->PageShift][destH->PageMask & copyIndex];
                        CXMLSOMCursor* destCursor = &s->Pages[copyIndex >> s->PageShift][s->PageMask & copyIndex];
                        *(CopyObj*)destCursor = *(CopyObj*)cursor;   // 0x00592430
                        copyIndex++;
                    } while (copyIndex < destH->Count);
                }
            }
            s->Count = destH->Count;
        }
    }
    return *this;
}


struct CParamTextureInfo;
// Left on purpose: Guard is one of this function's local copies of the XML cursor-stack guard (CXMLSOMCursorSave's job: the
// document's cursor stack saved, then copied back at scope end); each guard here expands its own ctor / dtor body inline,
// with its own dead-read knob, which no single class gives (CXMLSOMCursorSave.h declares only the out-of-line dtor 0x0058c480).
struct Guard {
    HashTable2* destH;   // +0x00
    CXMLSOMDocumentBase* xmlData;  // +0x04
    Guard(CParamTextureInfo* o, CXMLSOMDocumentBase* x);   // defined inline after the class (the ctor form of CParamScreenPiece::ReadFromXMLSOM 0x005b8ae0's GuardA)
    ~Guard()
    {
        (*(HashTable2*)&xmlData->CursorStack) = *destH;   // 0x00592040's body inline (the binary's 0x005b2ef0)
    }
};

// Left on purpose: this file keeps its own declaration of CParamTextureInfo: it keeps its own ArrayClass2 declaration and
// its saved cursors are HashTable2 (see their notes), which CParamTextureInfo.h's members need. Member names as CParamTextureInfo.h.
struct CParamTextureInfo : CParamClass {   // this file's layout view of the real class (CParamClass is 0x20 bytes)
    CParamSize Size;                    // +0x20
    HashTable2 SavedCursors;            // +0x44
    virtual bool ReadFromXMLSOM(CXMLSOMDocument& xmlData);   // 0x005b2ca0 slot 4
};

inline Guard::Guard(CParamTextureInfo* o, CXMLSOMDocumentBase* x) : destH(&o->SavedCursors), xmlData(x)
{
    HashTable2* d = destH;
    HashTable2* s = (HashTable2*)&x->CursorStack;
    int itemIndex;
    void* srcItem;

    if (d != s) {
        ((ArrayClass2<CXMLSOMCursor>*)(d))->Assure(0);   // 0x00592130
        if (d->Pages != 0)
            d->Count = 0;
        if (s->Count != 0) {
            ((ArrayClass2<CXMLSOMCursor>*)(d))->Assure(s->Count);   // 0x00592130
            if (d->Valid != 0) {
                itemIndex = 0;
                if (s->Count > 0) {
                    do {
                        ((ArrayClass2<CXMLSOMCursor>*)d)->GetElementRefIdx(itemIndex).operator=(((ArrayClass2<CXMLSOMCursor>*)s)->GetElementRefIdx(itemIndex));   // 0x00592490 (2), 0x00592430
                        itemIndex++;
                    } while (itemIndex < s->Count);
                }
            }
            d->Count = s->Count;
        }
    }
}
bool CParamTextureInfo::ReadFromXMLSOM(CXMLSOMDocument& xmlData)   // 0x005b2ca0
{
    CParamClass::ReadFromXMLSOM(xmlData); // 0x005b2620

    // Source shape: no destH local here; the guard's ctor takes it from this

    {
    Guard guard(this, &xmlData);

    // Left on purpose (measured): the document through this local pointer; with xmlData's own calls in its place the build reads 0 of 4
    CXMLSOMDocumentBase* xd = &xmlData;

    if (xd->CursorPush() != 0) {   // 0x0058bbd0
        do {
            CXMLSOMCursor* cursor = &xd->Cursor();   // 0x0058b510 (definer returns CXMLSOMCursor&)
            if (cursor->Node.Node == 0) {
                CXMLSOMNode* nd = new CXMLSOMNode;
                cursor->Node.Node = nd;
                nd->RefCount = 1;
            }

            CXMLSOMNode* node = cursor->Node.Node;
            if (node->NodeType == 0) {
                CXMLSOMCursor* docCursor = &xd->Cursor();   // 0x0058b510 (definer returns CXMLSOMCursor&)
                int cur = (int)docCursor->Node.Node;
                if (cur == 0) {
                    Element* e = new Element();
                    docCursor->Node.Node = (CXMLSOMNode*)e;
                    e->RefCount = 1;
                }
                Element* el = (Element*)docCursor->Node.Node;
                if (el->Name == (unsigned char*)"Size") {  // 0x00576cc0; 0x0062ba70
                    Size.ReadFromXMLSOM(xmlData);   // CParamSize::ReadFromXMLSOM 0x005b2ae0
                    break;
                }
            }
        } while (xd->CursorNextSibling() != 0);   // 0x0058bdd0
    }
    }

    return 1;
}
