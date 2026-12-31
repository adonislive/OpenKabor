// Left on purpose (measured): a local declaration of ArrayClass2.h's template; on ArrayClass2.h
// XMLMerge compiles to 720 bytes instead of 672 (the header's inline page-size init in place of the call to 0x00592840).
template <class T> class ArrayClass2 {   // declaration only: the compiler-generated copy ?Init@?$ArrayClass2@VCXStr@@@@QAEXH@Z (0x00592840; defined by 0x005ad890's object, compiler_generated.txt)
public: void Init(int pageSize);   // 0x00592840
};
class CXStr;
// 0x0058e4c0 CXMLSOMDocumentBase::XMLMerge(CXMLSOMDocumentBase&) -- copies the other document's top children under this one's
// Left on purpose: the by-value CXMLSOMNodePtr that CursorSetPtr 0x0058b9f0 takes is built by inline code the shared
// CXMLSOMNodePtr.h does not have, so this file's CXMLSOMNode / Element (the node, its ctor inline) / CXMLSOMNodePtr /
// CXMLSOMCursorTraverseChildren / CXMLSOMDocumentBase declarations stay, with the headers' field names.
// Source shape: the CXStr temporary made by an implicit conversion, as CContextMenu::AddSeparator 0x00417a41 and
// CSkillsSelectWnd::UpdateAll 0x00432492 make theirs.
// The element / table loop has the shape of CXMLSOMDocumentBase::CursorFind 0x0058bed0's.

#pragma optimize("ty", on)


#include "CXStr.h"
extern "C" char strings_XMLMergeExpectedASchemaSectionInOtherDoc[];   // 0x0062ae04
inline void* __cdecl operator new(unsigned int, void* p) { return p; }
class CXMLSOMNode {           // this file's view of CXMLSOMNode.h (its members as declared there)
public:
    static void* __cdecl operator new(unsigned int size);      // 0x00591b00
    static void __cdecl operator delete(void* p);              // 0x00591c40 (CXMLSOMNode.h)
    CXMLSOMNode();                                             // 0x0058b490
    CXMLSOMNode(int) {}                                        // inline and empty -- Element's base is built with no code (the original builds its fields inline here)
};
// Left on purpose: a local look-alike of ArrayClass2 (its 0x1C bytes) with this function's own construction / copy forms;
// ArrayClass2.h's ctor, Reset and operator= are inline, and on it the sibling files tried change their code
// (XMLMerge 0x0058e4c0, the CParam ReadFromXMLSOM / WriteToXMLSOM files 0x005b8160 / 0x005b8450 / 0x005b2ca0 / 0x005b2fe0: measured).
struct HashTable {
    char pad[0x1c];
    HashTable(int cap) { ((ArrayClass2<CXStr>*)this)->Init(cap); }   // 0x00592840
};


struct Element : CXMLSOMNode {   // (placement): CXMLSOMNode's own operator new / delete (0x00591b00 / 0x00591c40), as the original's new-expression cleanup calls 0x00591c40 directly
    int NodeType;
    volatile int Name;
    int Value;
    HashTable Attributes;     // 0x0c
    HashTable Children;     // 0x28
    int SourceFile;
    int SourceLine;
    int RefCount;
    Element() : CXMLSOMNode(0), Name(0), Value(0), Attributes(0x20), Children(0x20)
    {
        SourceFile = 0;
        RefCount = 1;
        NodeType = 0;
        SourceLine = -1;
    }
};


class CXMLSOMDocumentBase;
// Left on purpose (measured): this file's own CXMLSOMNodePtr, with the members it uses named as CXMLSOMNodePtr.h; with CXMLSOMNodePtr.h in its place the file does not compile (C2511: 'CXMLSOMNodePtr::CXMLSOMNodePtr': overloaded member function 'void (int *)' not).
class CXMLSOMNodePtr {         // this file's CXMLSOMNodePtr (see above): the by-value pointer CursorSetPtr takes
public:
    int Node;
    CXMLSOMNodePtr(int* slot);                  // inline: built from the cursor's node (Assure, then a reference)
    CXMLSOMNodePtr(Element** slot);             // inline: the same, the node ctor inline
    ~CXMLSOMNodePtr();                          // 0x004023b4
};
class CXMLSOMCursor;

struct CXMLSOMCursorTraverseChildren {   // was MergeGuard_e4c0 (+ the former view's Cursor), the real name, so its pick-any dtor copy is discarded by name
    char Pushed;   // +0x00 (CXMLSOMCursorSave.h: bool)
    char AtFirstChild;        // +0x01 (CXMLSOMCursorSave.h: bool)
    char pad[2];
    CXMLSOMDocumentBase* Document;    // +0x04
    CXMLSOMCursorTraverseChildren(CXMLSOMDocumentBase* src);
    ~CXMLSOMCursorTraverseChildren();
    CXMLSOMCursor& Cursor();                    // 0x0058e760 (from this file's former class view)
};

// Left on purpose (measured): this file's own CXMLSOMDocumentBase, with the members it uses named as CXMLSOMDocumentBase.h; with CXMLSOMDocumentBase.h in its place the file does not compile (C2953: 'ArrayClass2': template class has already been defined).
class CXMLSOMDocumentBase {    // this file's view of CXMLSOMDocumentBase.h (its members as declared there)
public:
    CXMLSOMCursor& Cursor();                    // 0x0058b510
    void CursorNewChild();                      // 0x0058b550
    void CursorNewSibling();                    // 0x0058b780
    void CursorSetPtr(CXMLSOMNodePtr ptr);      // 0x0058b9f0
    bool CursorPush();                          // 0x0058bbd0
    bool CursorPop();                           // 0x0058bda0
    bool CursorNextSibling();                   // 0x0058bdd0
    bool CursorFind(CXStr name);                // 0x0058bed0
    bool XMLMerge(CXMLSOMDocumentBase& other);  // 0x0058e4c0
    char pad[0x7c];                             // (the vtable pointer and the members before the error message)
    CXStr ErrorMsg;                           // +0x7C
};

// Left on purpose: the cursor's node reached through the cursor's address (its first word) -- this file's own CXMLSOMNodePtr is built from
// it (the inline ctor: Assure, then a reference), and CXMLSOMCursor is only declared here: CXMLSOMCursor.h brings CXMLSOMNodePtr.h, which
// clashes with this file's own CXMLSOMNodePtr (measured, see its note).
inline CXMLSOMNodePtr::CXMLSOMNodePtr(int* slot)
{
    if (*slot == 0) {
        void* p = CXMLSOMNode::operator new(0x50);      // 0x00591b00
        int n = p ? (int)::new (p) CXMLSOMNode : 0;     // 0x0058b490
        *slot = n;
        ((Element*)n)->RefCount = 1;
    }
    int nn = *slot;
    Node = nn;
    ((Element*)nn)->RefCount += 1;
}

inline CXMLSOMNodePtr::CXMLSOMNodePtr(Element** slot)
{
    if (*slot == 0) {
        Element* e = new Element();
        *slot = e;
        e->RefCount = 1;
    }
    int nn = (int)*slot;
    Node = nn;
    ((Element*)nn)->RefCount += 1;
}

inline CXMLSOMCursorTraverseChildren::CXMLSOMCursorTraverseChildren(CXMLSOMDocumentBase* src)
{
    Document = src;
    Pushed = src->CursorPush();       // 0x0058bbd0
    AtFirstChild = 1;
}

inline CXMLSOMCursorTraverseChildren::~CXMLSOMCursorTraverseChildren()
{
    if (Pushed) Document->CursorPop();   // 0x0058bda0
}

extern "C" int g_ctx_pad_CXMLSOMDocumentBase_XMLMerge(int a, int b) { return a * b + 1; }   // 0x0058e4c0; the same original pad, named per file (as 0x00579dc0's g_ctx_pad_sit): one shared name _g_ctx_pad would be defined in 32 objects (a link duplicate)

// Link-steering item, NOT recovered source: eqgame has ~CXMLSOMCursorTraverseChildren's
// copy right BEFORE this main; the never-called helper (/OPT:REF drops it) at inline_depth(0) makes this object emit it here.
#pragma inline_depth(0)
void tu_context_0058e4c0_1(CXMLSOMCursorTraverseChildren* p) { p->CXMLSOMCursorTraverseChildren::~CXMLSOMCursorTraverseChildren(); }   // Link-steering item, NOT recovered source
#pragma inline_depth()

bool CXMLSOMDocumentBase::XMLMerge(CXMLSOMDocumentBase& other)   // 0x0058e4c0
{
    CXMLSOMDocumentBase* sourceSchema = &other;
    if (!CursorFind("Schema")) {             // 0x0058bed0; 0x0062ace0
        ErrorMsg = strings_XMLMergeExpectedASchemaSectionInOtherDoc + 56;   // CXStr::operator=(const char*) 0x00576190; 0x0062ae3c
        return 0;
    }
    if (!sourceSchema->CursorFind("Schema")) {   // 0x0058bed0; 0x0062ace0
        ErrorMsg = strings_XMLMergeExpectedASchemaSectionInOtherDoc;   // CXStr::operator=(const char*) 0x00576190; 0x0062ae04
        return 0;
    }
    char firstChild = 1;
    CXMLSOMCursorTraverseChildren g(sourceSchema);
    char* pMore = &g.Pushed;
    while (1) {
        if (*pMore == 0) break;
        if (g.AtFirstChild) {
            g.AtFirstChild = 0;
        } else {
            char hasSibling = g.Document->CursorNextSibling();   // 0x0058bdd0
            if (hasSibling == 0) break;
        }
        if (firstChild) CursorNewChild(); else CursorNewSibling();   // 0x0058b550, 0x0058b780
        firstChild = 0;
        int* currentNode = (int*)&((CXMLSOMCursorTraverseChildren*)&g)->Cursor();   // 0x0058e760 (Left on purpose: the cursor's address for this file's own CXMLSOMNodePtr ctor, see its note)
        CursorSetPtr(currentNode);                  // 0x0058b9f0
    }
    if (!CursorFind("Schema")) {             // 0x0058bed0; 0x0062ace0
        ErrorMsg = strings_XMLMergeExpectedASchemaSectionInOtherDoc + 56;   // CXStr::operator=(const char*) 0x00576190; 0x0062ae3c
        return 0;
    }
    if (!sourceSchema->CursorFind("Schema")) {   // 0x0058bed0; 0x0062ace0
        ErrorMsg = strings_XMLMergeExpectedASchemaSectionInOtherDoc;   // CXStr::operator=(const char*) 0x00576190; 0x0062ae04
        return 0;
    }
    while (sourceSchema->CursorNextSibling()) {     // 0x0058bdd0
        CursorNewSibling();                         // 0x0058b780
        int* sourceCursor = (int*)&sourceSchema->Cursor();    // 0x0058b510 (Left on purpose: the cursor's address for this file's own CXMLSOMNodePtr ctor, see its note)
        CursorSetPtr((Element**)sourceCursor);            // 0x0058b9f0
    }
    return 1;
}
#pragma optimize("", on)
