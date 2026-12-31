class CXMLSOMDocument;   // the virtual document parameter (CXMLData.h)
// 0x005b8450 CParamSliderDrawTemplate::WriteToXMLSOM (Mac, MMOBUGS EQClasses.h:3426): CParamClass's part (0x005b2660); a new "Thumb"
// child node, written by Thumb (the document's cursor stack saved in SavedCursors around it); then the three animation ids
// (Ui2DAnimation object ids: CXMLSOMDocument::SetValueObjectId 0x005c5430); returns true


class CXMLSOMNode;   // the file's view of the node class, defined below Hash_8450 (it holds two of them)

#include "CXStr.h"
#include "CParamClass.h"   // CParamClass::WriteToXMLSOM 0x005b2660

#include "CXMLSOMCursor.h"   // the real class
#include "CXMLSOMNodePtr.h"   // the real class
// Left on purpose (measured): a local declaration of ArrayClass2.h's template; on ArrayClass2.h
// WriteToXMLSOM compiles to 720 bytes instead of 704 (the header's inline page-size init in place of the call to 0x00592840).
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

// Left on purpose: ObjRef_8450 is this file's form of CXMLSOMCursor (the node pointer + the index) for its own local declarations (see the file's notes),
// with the assignment bodies (and their dead-read knobs) this function's code expands inline.
struct ObjRef_8450 {   // the 8-byte element (CXMLSOMCursor: the node pointer + the index)
    int Node;
    int ChildIdx;
    ObjRef_8450& CursorAssign(const ObjRef_8450& other)   // 0x00592430's body (CXMLSOMCursor::operator=): the node assign + the index
    {
        *(CXMLSOMNodePtr*)this = *(const CXMLSOMNodePtr*)&other;   // 0x0058b990
        ChildIdx = other.ChildIdx;
        return *this;
    }
};
// ~HtCopier_8450 = 0x00592040's body written in the dtor -> ObjRef_8450::CursorAssign (0x00592430's body) ->
// CXMLSOMNodePtr::operator= 0x0058b990, all inline (made
// under "t" as 0x005b2ef0 / 0x0058b990 are): the out-of-line ~HtCopier_8450 inlines all of it (the binary's 0x005b2ef0); in the
// main's expansion the knob in CXMLSOMNodePtr::operator= 0x0058b990 makes the node assign a call, as the original's (its body is
// below CXMLSOMNode's definition).
// Left on purpose (measured): Hash_8450 is this function's own form of its class's ArrayClass2<CXMLSOMCursor> member (the saved
// cursors), with the inline member bodies this function expands. Typed on ArrayClass2.h's template in its place (the element type kept, the
// fields renamed, its own members dropped for the header's), this file's code changes: its first code section is 768 bytes, not 704.
struct Hash_8450 {
    int PageSize;
    int PageMask;
    int PageShift;
    ObjRef_8450** Pages;
    int Count;
    int PageCount;
    char Valid;
    ObjRef_8450* GetElementRefIdx(int idx)   // 0x00592490
    {
        return &Pages[idx >> PageShift][PageMask & idx];
    }
};

struct HashN_8450 : Hash_8450 {
    HashN_8450(int cap) { ((ArrayClass2<CXStr>*)this)->Init(cap); }   // 0x00592840
};

// Left on purpose (measured): this file's own CXMLSOMNode, with the members it uses named as CXMLSOMNode.h; with CXMLSOMNode.h in its place the file does not compile (C2953: 'ArrayClass2': template class has already been defined).
class CXMLSOMNode {   // the node the main allocates: the definer's class (CXMLSOMNode.h: pool operator new / delete 0x00591b00 / 0x00591c40, dtor 0x004023da), here with the fields and the inline constructor this file builds (as a class derived from CXMLSOMNode, once ~CXMLSOMNode is declared, the new-expression needs a destruction state the original does not have)
public:
    static void* __cdecl operator new(unsigned int size);   // 0x00591b00
    static void __cdecl operator delete(void* p);            // 0x00591c40 (CXMLSOMNode.h)
    ~CXMLSOMNode();                                          // 0x004023da
    int NodeType;
    volatile int Name;
    int Value;
    HashN_8450 Attributes;
    HashN_8450 Children;
    int SourceFile;
    int SourceLine;
    int RefCount;


    CXMLSOMNode() : Name(0), Value(0), Attributes(0x20), Children(0x20)
    {
        SourceFile = 0;
        RefCount = 1;
        NodeType = 0;
        SourceLine = -1;
    }
};

#pragma optimize("t", on)
inline CXMLSOMNodePtr& CXMLSOMNodePtr::operator=(const CXMLSOMNodePtr& other)   // 0x0058b990 (the real member, file-local inline)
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
#pragma optimize("", on)




#include "CParamButtonDrawTemplate.h"   // the +0x20 member
// Left on purpose: this file keeps its own declaration of CParamSliderDrawTemplate: it keeps its own ArrayClass2
// declaration and its saved cursors are Hash_8450 (see their notes). Member names as CParamSliderDrawTemplate.h.
struct CParamSliderDrawTemplate : CParamClass {   // the real class, this file's layout view
    CParamButtonDrawTemplate Thumb;   // +0x20
    int Background;                   // +0x68
    int EndCapRight;                  // +0x6C
    int EndCapLeft;                   // +0x70
    Hash_8450 SavedCursors;           // +0x74

    virtual bool WriteToXMLSOM(CXMLSOMDocument& srcComponent);   // 0x005b8450 slot 5
};

// the guard: its ctor copies the document's cursor stack into SavedCursors, its dtor copies it back (its out-of-line copy is 0x005b2ef0)
#pragma optimize("t", on)
// Left on purpose: HtCopier_8450 is a local helper of this CParam function for its class's ArrayClass2<CXMLSOMCursor> member (the saved cursors), used around 0x00592490; it goes with that function's own conversion (XML family work).
struct HtCopier_8450 {
    Hash_8450* source;   // +0
    CXMLSOMDocumentBase* doc;   // +4 the document (its CursorStack)

    HtCopier_8450(CParamSliderDrawTemplate* o, CXMLSOMDocumentBase* c) : source(&o->SavedCursors), doc(c)
    {
        Hash_8450* srcHt = (Hash_8450*)&c->CursorStack;
        if (source != srcHt) {
            ((ArrayClass2<CXMLSOMCursor>*)(source))->Assure(0);   // 0x00592130
            if (source->Pages != 0)
                source->Count = 0;
            int srcCount = srcHt->Count;
            if (srcCount != 0) {
                ((ArrayClass2<CXMLSOMCursor>*)(source))->Assure(srcCount);   // 0x00592130
                int i;
                if (source->Valid && (i = 0, srcHt->Count > 0)) {
                    do {
                        ((CXMLSOMCursor*)source->GetElementRefIdx(i))->operator=(   // 0x00592490; 0x00592430
                            *(CXMLSOMCursor*)srcHt->GetElementRefIdx(i));   // 0x00592490
                        i++;
                    } while (i < srcHt->Count);
                }
                source->Count = srcHt->Count;
            }
        }
    }

    ~HtCopier_8450()
    {
        Hash_8450* d2 = (Hash_8450*)&doc->CursorStack;   // 0x00592040's body (the generic array-assign form), written in the dtor
        Hash_8450* s2 = source;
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
                            ObjRef_8450* se = &s2->Pages[i >> s2->PageShift][s2->PageMask & i];
                            ObjRef_8450* de = &d2->Pages[i >> d2->PageShift][d2->PageMask & i];
                            de->CursorAssign(*se);   // 0x00592430's body: the node assign (0x0058b990, a call in the main) + the index
                            i++;
                        } while (i < s2->Count);
                    }
                }
                d2->Count = s2->Count;
            }
        }
    }
};

class CXMLSOMDocument {   // the definer's class (CXMLSOMDocument.h: ?SetValueObjectId@CXMLSOMDocument@@QAE_NVCXStr@@0I@Z, 0x005c5430; declared here with only the member this file needs)
public:
    bool SetValueObjectId(CXStr cls, CXStr name, unsigned int id);
};
bool CParamSliderDrawTemplate::WriteToXMLSOM(CXMLSOMDocument& srcComponent)   // 0x005b8450
{
    CParamClass::WriteToXMLSOM(srcComponent);   // 0x005b2660 (the base-class member, called directly)

    {
        HtCopier_8450 copier(this, (CXMLSOMDocumentBase*)&srcComponent);

        ((CXMLSOMDocumentBase*)&srcComponent)->CursorNewChild();   // 0x0058b550
        CXMLSOMNodePtr* slot = &((CXMLSOMDocumentBase*)&srcComponent)->Cursor().Node;   // 0x0058b510 (definer returns CXMLSOMCursor&)

        if (slot->Node == 0) {
            CXMLSOMNode* node = new CXMLSOMNode();
            slot->Node = node;
            node->RefCount = 1;
        }

        CXMLSOMNode* item = slot->Node;
        ((CXStr*)&item->Name)->operator=("Thumb"); // 0x00576190; 0x0062bc94
        Thumb.WriteToXMLSOM(srcComponent);   // CParamButtonDrawTemplate::WriteToXMLSOM 0x005b5080 (a virtual call)
    }

    srcComponent.SetValueObjectId(CXStr("Background"), CXStr("Ui2DAnimation"), Background); // 0x005c5430; 0x0062bba0; 0x0062ba4c
    srcComponent.SetValueObjectId(CXStr("EndCapRight"), CXStr("Ui2DAnimation"), EndCapRight); // 0x005c5430; 0x0062bb78; 0x0062ba4c
    srcComponent.SetValueObjectId(CXStr("EndCapLeft"), CXStr("Ui2DAnimation"), EndCapLeft); // 0x005c5430; 0x0062bb6c; 0x0062ba4c
    return 1;
}
#pragma optimize("", on)
