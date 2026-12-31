class CXMLSOMDocument;   // the virtual document parameter (CXMLData.h)
#include "CXMLSOMCursor.h"   // the real class
#include "CXMLSOMNodePtr.h"   // the real class
// Left on purpose (measured): a local declaration of ArrayClass2.h's template; ArrayClass2.h brings in
// CXStr.h, which clashes with this file's own CXStr: on it the file does not compile ('CXStr' : 'class' type redefinition).
template <class T> class ArrayClass2 {   // definer's declaration (ArrayClass2.h; ?Assure@?$ArrayClass2@VCXMLSOMCursor@@@@QAEXH@Z)
public:
    void Assure(int count);   // <CXMLSOMCursor>: 0x00592130
    void Init(int pageSize);   // <CXStr>: the compiler-generated copy 0x00592840 (compiler_generated.txt; defined by 0x005ad890's object)
};
class CXStr;   // (this file's class CXStr is defined below)
// 0x005bdeb0 CParamSpellGem::WriteToXMLSOM (Mac, MMOBUGS EQClasses.h:3442): writes the CParamControl part
// (CParamControl::WriteToXMLSOM 0x005bae30); then, with the document's cursor stack saved in SavedCursors (the guard; copied back at
// scope end, its dtor's out-of-line copy 0x005b2ef0), adds a child node (CursorNewChild 0x0058b550) named "SpellGemDrawTemplate" and
// writes it (CParamSpellGemDrawTemplate::WriteToXMLSOM 0x005b5ae0, a virtual); then the spell icon offsets
// (CXMLSOMDocumentBase::SetValue 0x0058d2b0); returns true
#include "Interlocked.h"

#pragma optimize("t", on)


class CParamControl {   // the definer's class (CParamControl::WriteToXMLSOM 0x005bae30, a virtual)
public:
    virtual bool WriteToXMLSOM(CXMLSOMDocument& doc);   // 0x005bae30
};
class CXMLSOMNode {   // the definer's class (CXMLSOMNode.h: ??2CXMLSOMNode@@SAPAXI@Z, its pool operator new 0x00591b00)
public:
    static void* __cdecl operator new(unsigned int size);   // 0x00591b00
};


// Left on purpose (measured): HashT is the layout of its class's ArrayClass2<CXMLSOMCursor> member (the saved cursors) for this function. This file
// defines its own CXStr (below), and ArrayClass2.h brings in CXStr.h: with the header the file does not compile ('CXStr' : 'class' type
// redefinition, measured and again). The local ArrayClass2 declaration above has members only, so the fields are HashT's.
struct HashT {
    int PageSize;
    int PageMask;
    int PageShift;
    CXMLSOMCursor** Pages;
    int Count;
    int PageCount;
    char Valid;
    HashT() {}
    HashT(int n) { ((ArrayClass2<CXStr>*)this)->Init(n); }   // 0x00592840
};

// The object's string member is this class too: the same code (measured).
// The by-value temporaries in the tail: real CXStr with ctor + dtor.
// Left on purpose (measured): this file's own CXStr; on CXStr.h instead this function's code changes.
class CXStr {
public:
    int rep;
    CXStr() : rep(0) {}
    CXStr(const char* s);
    CXStr(const CXStr& src) {
        int* p = (int*)src.rep;
        if (p) { int zero; int* volatile vp = p; INTERLOCKED_INCREMENT(vp, zero); }
        rep = src.rep;
    }
    CXStr& operator=(const char* s);   // 0x00576190
};

// Left on purpose (measured): Obj is CXMLSOMNode (a node) in this file's own form; as CXMLSOMNode (its header's fields at
// the same offsets) the file does not compile (C2039: 'RefCount' : is not a member of 'CXMLSOMNode');
// this file declares its own CXMLSOMNode (see its note), which does not carry the fields this view reaches.
// It also carries inline member bodies that this function's code expands.
struct Obj {
    int NodeType;
    CXStr Name;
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
    static void* operator new(unsigned int sz) { return (void*)CXMLSOMNode::operator new(sz); }   // 0x00591b00 (the definer, CXMLSOMNode::operator new)
};

class CMemoryStream;
// Left on purpose: this file's own CParamSpellGemDrawTemplate, its virtuals only, in CParamSpellGemDrawTemplate.h's slot order (vtable
// 0x005eb984; the header brings CXStr.h, which clashes with this file's own CXStr): its WriteToXMLSOM 0x005b5ae0 is called through slot 5 below
class CParamSpellGemDrawTemplate {
public:
    virtual ~CParamSpellGemDrawTemplate();              // 0x005b58d0 (slot 0: the scalar deleting dtor 0x005b58b0)
    virtual int  GetStreamSize();                       // 0x005b5940
    virtual void ReadFromStream(CMemoryStream&);        // 0x005b5950
    virtual void WriteToStream(CMemoryStream&);         // 0x005b59a0
    virtual bool ReadFromXMLSOM(CXMLSOMDocument&);      // 0x005b59f0
    virtual bool WriteToXMLSOM(CXMLSOMDocument&);       // 0x005b5ae0 (slot 5)
};

// Left on purpose: this file's own CXMLSOMDocumentBase, with CXMLSOMDocumentBase.h's first members (names and types) and the methods
// this file calls; the header includes ArrayClass2.h, which clashes with this file's measured local ArrayClass2 declaration (C2953).
class CXMLSOMDocumentBase {   // definers' declarations (CXMLSOMDocumentBase.h)
public:
    virtual ~CXMLSOMDocumentBase();                      // 0x0058e0b0 (vtable 0x005eadfc)
    CXMLSOMNodePtr             Root;                     // +0x04
    ArrayClass2<CXMLSOMCursor> CursorStack;              // +0x08
    CXMLSOMCursor& Cursor();                 // 0x0058b510
    void CursorNewChild();                   // 0x0058b550
    bool SetValue(CXStr name, int value);    // 0x0058d2b0
};
// the document as CXMLSOMDocument.h declares it (vtable 0x005eb008), on this file's own CXMLSOMDocumentBase above
class CXMLSOMDocument : public CXMLSOMDocumentBase {
public:
    virtual ~CXMLSOMDocument();   // 0x00596a10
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
        HashT* s2 = dst;
        HashT* d2 = (HashT*)&base->CursorStack;
        if (d2 != s2) {
            ((ArrayClass2<CXMLSOMCursor>*)(d2))->Assure(0);   // 0x00592130
            if (d2->Pages != 0) d2->Count = 0;
            if (s2->Count != 0) {
                ((ArrayClass2<CXMLSOMCursor>*)(d2))->Assure(s2->Count);   // 0x00592130
                if (d2->Valid) {
                    int i = 0;
                    while (i < s2->Count) {
                        CXMLSOMCursor* se = &s2->Pages[i >> s2->PageShift][s2->PageMask & i];
                        int m = d2->PageMask;
                        CXMLSOMCursor* de = &d2->Pages[i >> d2->PageShift][m & i];
                        de->Node = se->Node;   // 0x0058b990
                        de->ChildIdx = se->ChildIdx;
                        ++i;
                    }
                }
                d2->Count = s2->Count;
            }
        }
    }
};

// Left on purpose (measured): CParamSpellGem_v is CParamSpellGem's layout as this function reads it, members named as the header
// (SavedCursors in this file's HashT form): CParamSpellGem.h brings CXStr.h, which clashes with this file's own CXStr (measured above);
// with CParamSpellGem.h the file does not compile (C2011: 'CXStr' : 'class' type redefinition).
struct CParamSpellGem_v {
    char CParamControl_part[0xe8];   // +0x00 the CParamControl part (not read here)
    CParamSpellGemDrawTemplate SpellGemDrawTemplate;   // +0xE8 the draw template (only its WriteToXMLSOM, slot 5, is called)
    char SpellGemDrawTemplate_rest[0x114 - 0xec];
    int SpellIconOffsetX;            // +0x114
    int SpellIconOffsetY;            // +0x118
    HashT SavedCursors;              // +0x11C
};

// the real class, minimal (this file has its own CParamControl / CXStr views, so not CParamSpellGem.h)
struct CParamSpellGem : CParamControl {
    virtual bool WriteToXMLSOM(CXMLSOMDocument&);   // 0x005bdeb0 slot 5
};

bool CParamSpellGem::WriteToXMLSOM(CXMLSOMDocument& param)   // 0x005bdeb0
{
    CParamControl::WriteToXMLSOM(param);   // 0x005bae30 (a qualified, direct call on this)

    {
        CopyBackGuard guard(&((CParamSpellGem_v*)this)->SavedCursors, &param);

        param.CursorNewChild();   // 0x0058b550
        CXMLSOMCursor* entry = &param.Cursor();   // 0x0058b510 (definer returns CXMLSOMCursor&)
        if ((Obj*)entry->Node.Node == 0) {
            Obj* obj = new Obj();
            entry->Node.Node = (CXMLSOMNode*)obj;
            obj->RefCount = 1;
        }

        Obj* o = (Obj*)entry->Node.Node;
        ((CXStr*)&o->Name)->operator=("SpellGemDrawTemplate");   // 0x00576190; 0x0062ba0c
        ((CParamSpellGem_v*)this)->SpellGemDrawTemplate.WriteToXMLSOM(param);   // vtable slot 5 (CParamSpellGemDrawTemplate::WriteToXMLSOM 0x005b5ae0)
    }

    param.SetValue(CXStr("SpellIconOffsetX"), ((CParamSpellGem_v*)this)->SpellIconOffsetX);   // 0x0058d2b0 (result unused); 0x0062bf90
    param.SetValue(CXStr("SpellIconOffsetY"), ((CParamSpellGem_v*)this)->SpellIconOffsetY);   // 0x0058d2b0 (result unused); 0x0062bf7c
    return 1;
}
