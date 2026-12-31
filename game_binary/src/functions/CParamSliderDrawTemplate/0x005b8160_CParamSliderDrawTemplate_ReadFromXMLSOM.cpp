class CXMLSOMDocument;   // the virtual document parameter (CXMLData.h)
#include "CParamClass.h"
// 0x005b8160 CParamSliderDrawTemplate::ReadFromXMLSOM (Mac, MMOBUGS EQClasses.h:3425): CParamClass's part (0x005b2620); Thumb read from
// its "Thumb" child (the document's cursor stack saved in SavedCursors around the search); then the three animation ids (Ui2DAnimation
// object ids: CXMLSOMDocument::GetValueObjectId 0x005c4ff0); returns true
#include "Interlocked.h"

#pragma optimize("t", on)



#include "CXStr.h"

#include "CXMLSOMCursor.h"   // the real class
#include "CXMLSOMNodePtr.h"   // the real class
// Left on purpose (measured): a local declaration of ArrayClass2.h's template; on ArrayClass2.h
// ReadFromXMLSOM compiles to 816 bytes instead of 752.
template <class T> class ArrayClass2 {   // definers' declarations (ArrayClass2.h; Assure / GetElementRefIdx of <CXMLSOMCursor>)
public:
    void Assure(int count);   // <CXMLSOMCursor>: 0x00592130
    T& GetElementRefIdx(int index) const;   // <CXMLSOMCursor>: 0x00592490
    void Init(int pageSize);   // <CXStr>: the compiler-generated copy 0x00592840 (compiler_generated.txt; defined by 0x005ad890's object)
};
class CXMLSOMNode {   // definer's declaration (CXMLSOMNode.h: ??0CXMLSOMNode@@QAE@XZ; only the constructor this file calls)
public:
    CXMLSOMNode();   // 0x0058b490
public:
    static void* __cdecl operator new(unsigned int size);   // 0x00591b00 (the definer, CXMLSOMNode.h: ??2CXMLSOMNode@@SAPAXI@Z)
    static void __cdecl operator delete(void* p);           // 0x00591c40
    ~CXMLSOMNode();                                         // 0x004023da
};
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
class CXMLSOMDocument {   // definer's declaration (CXMLSOMDocument.h)
public:
    bool GetValueObjectId(CXStr cls, CXStr name, unsigned int& id);   // 0x005c4ff0
};

// Left on purpose: HashEntry is this file's form of CXMLSOMCursor (the node pointer + the index) for its own local declarations (see the file's notes),
// with the assignment bodies (and their dead-read knobs) this function's code expands inline.
struct HashEntry {
    int Node;
    int ChildIdx;
    // the same assign behind an inline-cost knob: a call in the main's inlined ~MergeGuard, inline in its out-of-line
    // copy (0x005b2ef0)
    HashEntry& NodeAssign(const HashEntry& other)   // 0x0058b990
    {
        int dk = ((char*)this)[0] + ((char*)this)[1] + ((char*)this)[2] + ((char*)this)[3] + ((char*)this)[4] + ((char*)this)[5] + ((char*)this)[6] + ((char*)this)[7] + ((char*)this)[8] + ((char*)this)[9] + ((char*)this)[10] + ((char*)this)[11] + ((char*)this)[12] + ((char*)this)[13] + ((char*)this)[14] + ((char*)this)[15] + ((char*)this)[16] + ((char*)this)[17] + ((char*)this)[18] + ((char*)this)[19] + ((char*)this)[20] + ((char*)this)[21] + ((char*)this)[22] + ((char*)this)[23] + ((char*)this)[24] + ((char*)this)[25] + ((char*)this)[26] + ((char*)this)[27] + ((char*)this)[28] + ((char*)this)[29] + ((char*)this)[30] + ((char*)this)[31];   // inline-cost knob (dead reads, DCE'd)
        return (HashEntry&)(*(CXMLSOMNodePtr*)this = *(const CXMLSOMNodePtr*)&other);   // 0x0058b990
    }
};
// Left on purpose (measured): the cursor / node reads go through int* (CXMLSOMNodePtr::operator-> inlined: the node made when missing with RefCount 1,
// then its NodeType and Name, CXMLSOMNode.h's +0x00 / +0x04 / +0x4C); typed (CXMLSOMCursor* / CXMLSOMNode*) this object's code changes
// Left on purpose (measured): the inline CXMLSOMNodePtr::operator= body (0x0058b990's) keeps its int locals (old / src: the node pointers, +0x4C their
// RefCount); on CXMLSOMNode* locals this object's code changes.
inline CXMLSOMNodePtr& CXMLSOMNodePtr::operator=(const CXMLSOMNodePtr& other)   // 0x0058b990 (the real member, file-local inline)
{
    HashEntry* source = (HashEntry*)&other;
    if ((HashEntry*)this != source) {
        ((CXMLSOMNodePtr*)source)->Assure();   // 0x0058b250
        int old = ((HashEntry*)this)->Node;
        int newObj = source->Node;
        if (old != newObj) {
            if (old) {
                int refcount = *(int*)(old + 0x4c);
                refcount--;
                // Left on purpose (measured): the node pointer's count through int (see the note above the function)
                *(int*)(old + 0x4c) = refcount;
                int obj2 = ((HashEntry*)this)->Node;
                int rc = *(int*)(obj2 + 0x4c);
                if (rc <= 0 && obj2) {
                    ((CXMLSOMNode*)obj2)->CXMLSOMNode::~CXMLSOMNode();   // 0x004023da
                    CXMLSOMNode::operator delete((void*)obj2);   // 0x00591c40
                }
            }
            int src = source->Node;
            ((HashEntry*)this)->Node = src;
            if (src) {
                (*(int*)(src + 0x4c))++;
            }
        }
    }
    return *this;
}

// Left on purpose (measured): CopyHash is this function's own form of its class's ArrayClass2<CXMLSOMCursor> member (the saved
// cursors), with the inline member bodies this function expands. Typed on ArrayClass2.h's template in its place (the element type kept, the
// fields renamed, its own members dropped for the header's), this file's code changes: its first code section is 816 bytes, not 752.
struct CopyHash {
    int PageSize;        // +0x00
    int PageMask;          // +0x04
    int PageShift;         // +0x08
    HashEntry** Pages; // +0x0c
    int Count;         // +0x10
    int PageCount;    // +0x14
    char Valid;      // +0x18
};

// ctor = front copy (xmlDoc+8 -> this+0x74), dtor = back copy (this+0x74 -> xmlDoc+8)
// Left on purpose: MergeGuard is this function's local copy of the XML cursor-stack copy guard (its ctor and dtor copy the class's
// ArrayClass2<CXMLSOMCursor> and the document's +8 one both ways), not a view of ArrayClass2: it reaches the arrays through the
// labelled view CopyHash, in the written-out forms this function's code needs; the guard class belongs to the XML family.
struct MergeGuard {
    CopyHash* host;   // +0x00 = this+0x74
    void*     doc;    // +0x04 = xmlDocument
    MergeGuard(CopyHash* h, void* d) : host(h), doc(d) {
        int dc = ((char*)this)[0] + ((char*)this)[1] + ((char*)this)[2] + ((char*)this)[3] + ((char*)this)[4] + ((char*)this)[5] + ((char*)this)[6] + ((char*)this)[7] + ((char*)this)[8] + ((char*)this)[9] + ((char*)this)[10] + ((char*)this)[11] + ((char*)this)[12] + ((char*)this)[13] + ((char*)this)[14] + ((char*)this)[15] + ((char*)this)[16] + ((char*)this)[17] + ((char*)this)[18] + ((char*)this)[19] + ((char*)this)[20] + ((char*)this)[21] + ((char*)this)[22] + ((char*)this)[23] + ((char*)this)[24] + ((char*)this)[25] + ((char*)this)[26] + ((char*)this)[27] + ((char*)this)[28] + ((char*)this)[29] + ((char*)this)[30] + ((char*)this)[31];   // inline-cost knob (dead reads, DCE'd)
        CopyHash* dest = host;
        CopyHash* src  = (CopyHash*)&((CXMLSOMDocumentBase*)doc)->CursorStack;
        if (dest != src) {
            ((ArrayClass2<CXMLSOMCursor>*)(dest))->Assure(0);   // 0x00592130
            if (dest->Pages != 0) dest->Count = 0;
            if (src->Count != 0) {
                ((ArrayClass2<CXMLSOMCursor>*)(dest))->Assure(src->Count);   // 0x00592130
                if (dest->Valid) {
                    int c = src->Count;
                    int i = 0;
                    if (c > 0) do {
                        int* a = (int*)&((ArrayClass2<CXMLSOMCursor>*)src)->GetElementRefIdx(i);   // 0x00592490
                        ((ArrayClass2<CXMLSOMCursor>*)dest)->GetElementRefIdx(i).operator=(*(CXMLSOMCursor*)a);   // 0x00592490, 0x00592430
                        i++;
                    } while (i < src->Count);
                }
                dest->Count = src->Count;
            }
        }
    }
    ~MergeGuard() {
        CopyHash* sHash   = host;
        CopyHash* xmlHash = (CopyHash*)&((CXMLSOMDocumentBase*)doc)->CursorStack;
        int i;
        if (xmlHash != sHash) {
            ((ArrayClass2<CXMLSOMCursor>*)(xmlHash))->Assure(0);   // 0x00592130
            if (xmlHash->Pages != 0) xmlHash->Count = 0;
            if (sHash->Count != 0) {
                ((ArrayClass2<CXMLSOMCursor>*)(xmlHash))->Assure(sHash->Count);   // 0x00592130
                if (xmlHash->Valid) {
                    i = 0;
                    if (sHash->Count > 0) do {
                        HashEntry* se = &sHash->Pages[i >> sHash->PageShift][sHash->PageMask & i];
                        CopyHash* destHash = (CopyHash*)((char*)xmlHash);
                        HashEntry* de = &destHash->Pages[i >> destHash->PageShift][destHash->PageMask & i];
                        de->NodeAssign(*se);   // 0x0058b990's body (a call in the main, inline in the copy 0x005b2ef0)
                        de->ChildIdx = se->ChildIdx;
                        i++;
                    } while (i < sHash->Count);
                }
                xmlHash->Count = sHash->Count;
            }
        }
    }
};

// Left on purpose: a local look-alike of ArrayClass2 (its 0x1C bytes) with this function's own construction / copy forms;
// ArrayClass2.h's ctor, Reset and operator= are inline, and on it the sibling files tried change their code
// (XMLMerge 0x0058e4c0, the CParam ReadFromXMLSOM / WriteToXMLSOM files 0x005b8160 / 0x005b8450 / 0x005b2ca0 / 0x005b2fe0: measured).
struct ElemHash {
    char pad[0x1c];
    ElemHash(int cap) { ((ArrayClass2<CXStr>*)this)->Init(cap); }   // 0x00592840
};

struct Element {
    int NodeType;          // +0x00
    volatile int Name; // +0x04
    int Value;          // +0x08
    ElemHash Attributes;        // +0x0c
    ElemHash Children;        // +0x28
    int SourceFile;         // +0x44
    int SourceLine;         // +0x48
    int RefCount;         // +0x4c
    void* operator new(unsigned int sz) { return CXMLSOMNode::operator new(sz); }   // 0x00591b00 (the definer, CXMLSOMNode::operator new)
    Element() : Name(0), Value(0), Attributes(0x20), Children(0x20)
    {
        SourceFile = 0;
        RefCount = 1;
        NodeType = 0;
        SourceLine = -1;
    }
};


#include "CParamButtonDrawTemplate.h"   // the +0x20 member
// Left on purpose: this file keeps its own declaration of CParamSliderDrawTemplate: it keeps its own ArrayClass2
// declaration and its saved cursors are CopyHash (see their notes). Member names as CParamSliderDrawTemplate.h.
struct CParamSliderDrawTemplate : CParamClass {
    CParamButtonDrawTemplate Thumb;   // +0x20
    int Background;                   // +0x68
    int EndCapRight;                  // +0x6C
    int EndCapLeft;                   // +0x70
    CopyHash SavedCursors;            // +0x74 .. +0x8c
    virtual bool ReadFromXMLSOM(CXMLSOMDocument&);   // 0x005b8160 slot 4
};

bool CParamSliderDrawTemplate::ReadFromXMLSOM(CXMLSOMDocument& xmlDocument)   // 0x005b8160
{
    CParamClass::ReadFromXMLSOM(xmlDocument); // 0x005b2620

    {
        MergeGuard g(&SavedCursors, &xmlDocument);
        if (((CXMLSOMDocumentBase*)&xmlDocument)->CursorPush()) {   // 0x0058bbd0
            do {
                // Left on purpose (measured, see the note above): the cursor and its node through int*
                int* cur = (int*)&((CXMLSOMDocumentBase*)&xmlDocument)->Cursor();   // 0x0058b510 (definer returns CXMLSOMCursor&)
                if (*cur == 0) {
                    void* p = CXMLSOMNode::operator new(0x50);   // 0x00591b00 (the definer, CXMLSOMNode::operator new)
                    int n = p ? (int)&((CXMLSOMNode*)p)->CXMLSOMNode::CXMLSOMNode() : 0;   // 0x0058b490 (the definer's CXMLSOMNode constructor, called explicitly)
                    *cur = n;
                    *(int*)(n + 0x4c) = 1;
                }
                int* sub = (int*)*cur;
                if (*sub == 0) {
                    // Left on purpose (measured, see the note above): the cursor and its node through int*
                    int* cur2 = (int*)&((CXMLSOMDocumentBase*)&xmlDocument)->Cursor();   // 0x0058b510 (definer returns CXMLSOMCursor&)
                    if (*cur2 == 0) {
                        Element* e = new Element();
                        *cur2 = (int)e;
                        e->RefCount = 1;
                    }
                    int node = *cur2;
                    if (((CXStr*)(node + 4))->operator==((unsigned char*)"Thumb")) {   // 0x0062bc94
                        Thumb.ReadFromXMLSOM(xmlDocument);
                        break;
                    }
                }
            } while (((CXMLSOMDocumentBase*)&xmlDocument)->CursorNextSibling());   // 0x0058bdd0
        }
    }

    // the three animation ids
    xmlDocument.GetValueObjectId(CXStr("Background"), CXStr("Ui2DAnimation"), *(unsigned int*)&Background);   // 0x005c4ff0; 0x0062bba0; 0x0062ba4c
    xmlDocument.GetValueObjectId(CXStr("EndCapRight"), CXStr("Ui2DAnimation"), *(unsigned int*)&EndCapRight);   // 0x005c4ff0; 0x0062bb78; 0x0062ba4c
    xmlDocument.GetValueObjectId(CXStr("EndCapLeft"), CXStr("Ui2DAnimation"), *(unsigned int*)&EndCapLeft);   // 0x005c4ff0; 0x0062bb6c; 0x0062ba4c
    return true;
}
