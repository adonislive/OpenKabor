class CXMLSOMDocument;   // the virtual document parameter (CXMLData.h)
// 0x005ba8a0 CParamStaticHeader::WriteToXMLSOM (Mac, MMOBUGS EQClasses.h:3506): CParamStaticScreenPiece's part (0x005b99b0),
// FrameTemplate (a FrameTemplate object id: CXMLSOMDocument::SetValueObjectId 0x005c5430),
// TextReference (CXMLSOMDocumentBase::SetValue 0x0058d0e0); then a new "TextColor" child node, written by TextColor (the document's
// cursor stack saved in SavedCursors around it); returns true
#include "CParamStaticScreenPiece.h"
#include "Interlocked.h"

#pragma optimize("t", on)

#include "CXStr.h"
#include "CXMLSOMDocumentBase.h"   // the real class

// Left on purpose: Entry_ft is this file's form of CXMLSOMCursor (the node pointer + the index) for its own local declarations (see the file's notes),
// with the assignment bodies (and their dead-read knobs) this function's code expands inline.
struct Entry_ft {
    int Node;     // +0
    int ChildIdx;     // +4
    // 0x00592430's body (CXMLSOMCursor::operator=): the node assign + the index (inline in the out-of-line
    // ~ReverseGuard_ft, the binary's 0x005b2ef0; the main's expansion calls the node assign)
    Entry_ft& CursorAssign(const Entry_ft& other)   // 0x00592430
    {
        *(CXMLSOMNodePtr*)this = *(const CXMLSOMNodePtr*)&other;   // 0x0058b990
        ChildIdx = other.ChildIdx;
        return *this;
    }
};

// Left on purpose (measured): HashTable_ft is this function's own form of its class's ArrayClass2<CXMLSOMCursor> member (the saved
// cursors), with the inline member bodies this function expands. Typed as ArrayClass2.h's ArrayClass2<CXMLSOMCursor> in its place (the
// fields renamed, its own members dropped for the header's), this file's code changes: its first code section is 688 bytes, not 640.
struct HashTable_ft {
    int PageSize;            // +0
    int PageMask;          // +4
    int PageShift;         // +8
    Entry_ft** Pages;     // +0xc
    int Count;          // +0x10
    int PageCount;           // +0x14
    char Valid;          // +0x18 initialized
    HashTable_ft() {}
    HashTable_ft(int n) { int dsum = ((char*)this)[0] + ((char*)this)[1] + ((char*)this)[2] + ((char*)this)[3] + ((char*)this)[4] + ((char*)this)[5] + ((char*)this)[6] + ((char*)this)[7]; ((ArrayClass2<CXStr>*)this)->Init(n); } // 0x00592840; dsum = dead reads, the inline-budget knob: ArrayClass2.h's init declined into its out-of-line copy as in the original (measured: 8 and 12 reads identical; 0, 4 and 16 to 32 give other code)
};

// Source shape: Name is a member whose default constructor stores the 0 (an initializer, not a store in the constructor body).
// Left on purpose (measured): Zeroed_ft is CXStr (a string) in this file's own form; as CXStr (its header's fields at
// the same offsets) this function's code changes.
// It also carries inline member bodies that this function's code expands.
struct Zeroed_ft { int rep; Zeroed_ft() { rep = 0; } };

class CXMLSOMNode {   // the node the main allocates: the definer's class (CXMLSOMNode.h: pool operator new / delete 0x00591b00 / 0x00591c40, dtor 0x004023da), here with the fields and the inline constructor this file builds (as a class derived from CXMLSOMNode, once ~CXMLSOMNode is declared, the new-expression needs a destruction state the original does not have)
public:
    static void* __cdecl operator new(unsigned int size);   // 0x00591b00
    static void __cdecl operator delete(void* p);            // 0x00591c40 (CXMLSOMNode.h)
    ~CXMLSOMNode();                                          // 0x004023da
    int NodeType;            // +0
    Zeroed_ft Name;      // +4  -- its default constructor stores 0
    int Value;            // +8
    HashTable_ft Attributes;// +0xc
    HashTable_ft Children;//+0x28
    int SourceFile;           // +0x44
    int SourceLine;           // +0x48
    int RefCount;           // +0x4c
    // Source shape (measured): Value and both tables are member initializers, not stores in the constructor body
    CXMLSOMNode() : Value(0), Attributes(0x20), Children(0x20) {
        SourceFile = 0;
        RefCount = 1;
        NodeType = 0;
        SourceLine = -1;
    }
};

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


// Left on purpose: this file keeps its own declaration of CParamStaticHeader: its saved cursors are HashTable_ft
// (see its note). Member names as CParamStaticHeader.h.
struct CParamStaticHeader : CParamStaticScreenPiece {   // the real class, this file's layout view
    int FrameTemplate;           // +0xE0
    CXStr TextReference;         // +0xE4
    CParamRGB TextColor;         // +0xE8
    HashTable_ft SavedCursors;   // +0x118

    virtual bool WriteToXMLSOM(CXMLSOMDocument& src);   // 0x005ba8a0 slot 5
};

// guard: ctor does forward copy (myH<-otherH), dtor does reverse copy (otherH<-myH).
// Left on purpose: ReverseGuard_ft is one of this function's local copies of the XML cursor-stack guard (CXMLSOMCursorSave's job: the
// document's cursor stack saved, then copied back at scope end); each guard here expands its own ctor / dtor body inline,
// with its own dead-read knob, which no single class gives (CXMLSOMCursorSave.h declares only the out-of-line dtor 0x0058c480).
struct ReverseGuard_ft {
    HashTable_ft* myH;      // +0 = &owner->SavedCursors
    CXMLSOMDocumentBase*   other;    // +4 the document
    ReverseGuard_ft(CParamStaticHeader* owner, CXMLSOMDocumentBase* s) {
        other = s;
        myH = &owner->SavedCursors;
        HashTable_ft* otherH = (HashTable_ft*)&s->CursorStack;
        if (myH != otherH) {
            int i = 0;                     // Source shape: one zero local for Assure and the count
            ((ArrayClass2<CXMLSOMCursor>*)(myH))->Assure(i);   // 0x00592130
            if (myH->Pages) myH->Count = i;
            int srcSize = otherH->Count;
            if (srcSize) {
                ((ArrayClass2<CXMLSOMCursor>*)(myH))->Assure(srcSize);   // 0x00592130
                // Source shape: `if (Valid) while (k < Count)`, as in 0x005ba610's guard
                if (myH->Valid) {
                    int k = 0;             // a counter of its own, not the zero i
                    while (k < otherH->Count) {
                        // Source shape (measured): the mask read in place; as a named local the code changes
                        ((ArrayClass2<CXMLSOMCursor>*)(myH))->GetElementRefIdx(k).operator=(   // 0x00592490, 0x00592430
                            *(CXMLSOMCursor*)&otherH->Pages[k >> otherH->PageShift][otherH->PageMask & k]);
                        ++k;
                    }
                }
                // Source shape (measured): the count read again here; without it the code changes
                myH->Count = otherH->Count;
            }
        }
    }
    ~ReverseGuard_ft() {
        HashTable_ft* d2 = (HashTable_ft*)&other->CursorStack;   // 0x00592040's body (the generic array-assign form) written in the dtor (as 0x005b8450's ~HtCopier_8450): the out-of-line copy is the binary's 0x005b2ef0
        HashTable_ft* s2 = myH;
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
                            Entry_ft* se = &s2->Pages[i >> s2->PageShift][s2->PageMask & i];
                            Entry_ft* de = &d2->Pages[i >> d2->PageShift][d2->PageMask & i];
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

#pragma optimize("t", on)

class CXMLSOMDocument {   // the definer's class (CXMLSOMDocument.h: ?SetValueObjectId@CXMLSOMDocument@@QAE_NVCXStr@@0I@Z, 0x005c5430; declared here with only the member this file needs)
public:
    bool SetValueObjectId(CXStr cls, CXStr name, unsigned int id);
};
bool CParamStaticHeader::WriteToXMLSOM(CXMLSOMDocument& src)   // 0x005ba8a0
{
    CParamStaticScreenPiece::WriteToXMLSOM(src); // 0x005b99b0
    src.SetValueObjectId(CXStr("FrameTemplate"), CXStr("FrameTemplate"), FrameTemplate);  // 0x005c5430; 0x0062b9fc
    ((CXMLSOMDocumentBase*)&src)->SetValue(CXStr("TextReference"), TextReference);   // 0x0058d0e0; 0x0062be04

    ReverseGuard_ft guard(this, (CXMLSOMDocumentBase*)&src);

    ((CXMLSOMDocumentBase*)&src)->CursorNewChild();   // 0x0058b550
    CXMLSOMCursor* lastSlot = &((CXMLSOMDocumentBase*)&src)->Cursor();   // 0x0058b510 (definer returns CXMLSOMCursor&)
    if (!lastSlot->Node.Node) {
        CXMLSOMNode* e = new CXMLSOMNode();
        lastSlot->Node.Node = e;
        e->RefCount = 1;
    }
    CXMLSOMNode* le = lastSlot->Node.Node;
    ((CXStr*)&le->Name)->operator=("TextColor");   // Name: this file's Zeroed_ft form of the CXStr; 0x0062bcf4

    TextColor.WriteToXMLSOM(src);

    return 1;
}
