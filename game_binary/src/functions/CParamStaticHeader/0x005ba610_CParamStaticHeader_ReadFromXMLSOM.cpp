class CXMLSOMDocument;   // the virtual document parameter (CXMLData.h)
#include "CParamStaticHeader.h"
#include "CParamStaticScreenPiece.h"
// 0x005ba610 CParamStaticHeader::ReadFromXMLSOM (Mac, MMOBUGS EQClasses.h:3505): CParamStaticScreenPiece's part (0x005b9970),
// FrameTemplate (a FrameTemplate object id: CXMLSOMDocument::GetValueObjectId 0x005c4ff0),
// TextReference (CXMLSOMDocumentBase::GetValue 0x0058c700); then TextColor from its child node (the document's cursor stack saved in
// SavedCursors around the search); returns true
// Left on purpose (measured): this file's own CXMLSOMNode, with the members it uses named as CXMLSOMNode.h; with CXMLSOMNode.h in its place the object's first code section is 688 bytes, not 656.
class CXMLSOMNode {   // the definer's class (CXMLSOMNode.h: ??2CXMLSOMNode@@SAPAXI@Z, its pool operator new 0x00591b00)
public:
    static void* __cdecl operator new(unsigned int size);   // 0x00591b00
    int NodeType;
    char pad4[0x4c - 4];
    int RefCount;
    CXMLSOMNode() throw();   // 0x0058b490 (??0CXMLSOMNode@@QAE@XZ)
    static void __cdecl operator delete(void* p);   // 0x00591c40
    ~CXMLSOMNode();                                 // 0x004023da
};

#pragma optimize("t", on)

#include "CXStr.h"

// Left on purpose: Item is this file's form of CXMLSOMCursor (the node pointer + the index) for its own local declarations (see the file's notes),
// with the assignment bodies (and their dead-read knobs) this function's code expands inline.
struct Item {   // the 8-byte element (CXMLSOMCursor: the node pointer + the index)
    int Node;
    int ChildIdx;
    Item& CursorAssign(const Item& other)   // 0x00592430's body (CXMLSOMCursor::operator=): the node assign + the index
    {
        *(CXMLSOMNodePtr*)this = *(const CXMLSOMNodePtr*)&other;   // 0x0058b990
        ChildIdx = other.ChildIdx;
        return *this;
    }
};
// ~CopyBack = HashTable::operator= (0x00592040's body) -> Item::CursorAssign (0x00592430's body) -> CXMLSOMNodePtr::operator= 0x0058b990, all inline: the out-of-line ~CopyBack inlines
// all three (the binary's 0x005b2ef0); in the main's expansion the knob below makes the last one a call (0x0058b990), as
// the original's.
// Left on purpose (measured): the cursor / node reads go through int* (CXMLSOMNodePtr::operator-> inlined: the node made when missing with RefCount 1,
// then its NodeType and Name, CXMLSOMNode.h's +0x00 / +0x04 / +0x4C); typed (CXMLSOMCursor* / CXMLSOMNode*) this object's code changes.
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

// Left on purpose (measured): HashTable is this function's own form of its class's ArrayClass2<CXMLSOMCursor> member (the saved
// cursors), with the inline member bodies this function expands. Typed on ArrayClass2.h's template in its place (the element type kept, the
// fields renamed, its own members dropped for the header's), this file's code changes: its first code section is 576 bytes, not 656.
struct HashTable {
    int PageSize;
    int PageMask;
    int PageShift;
    Item** Pages;
    int Count;
    int PageCount;
    char Valid;
    HashTable() {}
    HashTable(int n) { int dsum = ((char*)this)[0] + ((char*)this)[1] + ((char*)this)[2] + ((char*)this)[3] + ((char*)this)[4] + ((char*)this)[5] + ((char*)this)[6] + ((char*)this)[7] + ((char*)this)[8] + ((char*)this)[9] + ((char*)this)[10] + ((char*)this)[11]; ((ArrayClass2<CXStr>*)this)->Init(n); }   // 0x00592840; dsum = dead reads, the inline-budget knob: ArrayClass2.h's init declined into its out-of-line copy as in the original (measured: 12 and 16 reads identical; 0 to 8 and 20 to 32 give other code)
    HashTable& operator=(const HashTable& other);   // 0x00592040's body (ArrayClass2<CXMLSOMCursor>::operator=), inline below
};
inline HashTable& HashTable::operator=(const HashTable& other)   // 0x00592040's body
{
    HashTable* d2 = this;
    HashTable* s2 = (HashTable*)&other;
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
                        Item* se = &s2->Pages[i >> s2->PageShift][s2->PageMask & i];
                        Item* de = &d2->Pages[i >> d2->PageShift][d2->PageMask & i];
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

// Left on purpose (measured): CXStrNoDtor is CXStr (a string) in this file's own form; as CXStr (its header's fields at
// the same offsets) this function's code changes.
// It also carries inline member bodies that this function's code expands.
struct CXStrNoDtor {
    int rep;
    CXStrNoDtor() { rep = 0; }
};

// Left on purpose (measured): CXMLSOMNode_v is CXMLSOMNode (a node) in this file's own form; as CXMLSOMNode (its header's fields at
// the same offsets) the file does not compile (C2275: 'CXMLSOMNode' : illegal use of this type as an expression).
// It also carries inline member bodies that this function's code expands.
struct CXMLSOMNode_v {
    int NodeType;
    CXStrNoDtor Name;
    int Value;
    HashTable Attributes;
    HashTable Children;
    int SourceFile;
    int SourceLine;
    int RefCount;
    void* operator new(unsigned int n) { return (void*)CXMLSOMNode::operator new(n); }   // 0x00591b00 (the definer, CXMLSOMNode::operator new)
    CXMLSOMNode_v() : Value(0), Attributes(0x20), Children(0x20)
    {
        SourceFile = 0;
        RefCount = 1;
        NodeType = 0;
        SourceLine = -1;
    }
};




#include "CXMLSOMDocument.h"   // the real classes (CXMLSOMDocument : CXMLSOMDocumentBase)


// Left on purpose: CopyBack is one of this function's local copies of the XML cursor-stack guard (CXMLSOMCursorSave's job: the
// document's cursor stack saved, then copied back at scope end); each guard here expands its own ctor / dtor body inline,
// with its own dead-read knob, which no single class gives (CXMLSOMCursorSave.h declares only the out-of-line dtor 0x0058c480).
struct CopyBack {
    HashTable* frameHashTable;
    CXMLSOMDocumentBase* xmlDocument;
    CopyBack(HashTable* f, CXMLSOMDocumentBase* x) : frameHashTable(f), xmlDocument(x)
    {
        HashTable* docHashTable = (HashTable*)&x->CursorStack;
        if (f != docHashTable) {
            ((ArrayClass2<CXMLSOMCursor>*)(f))->Assure(0);   // 0x00592130
            if (f->Pages != 0)
                f->Count = 0;
            if (docHashTable->Count != 0) {
                ((ArrayClass2<CXMLSOMCursor>*)(f))->Assure(docHashTable->Count);   // 0x00592130
                if (f->Valid) {
                    int itemIndex = 0;
                    while (itemIndex < docHashTable->Count) {
                        ((ArrayClass2<CXMLSOMCursor>*)f)->GetElementRefIdx(itemIndex).operator=(   // 0x00592490, 0x00592430
                            ((ArrayClass2<CXMLSOMCursor>*)docHashTable)->GetElementRefIdx(itemIndex));   // 0x00592490
                        itemIndex = itemIndex + 1;
                    }
                }
                f->Count = docHashTable->Count;
            }
        }
    }
    ~CopyBack()
    {
        (*(HashTable*)&xmlDocument->CursorStack) = *frameHashTable;   // 0x00592040's body inline (the binary's 0x005b2ef0)
    }
};

bool CParamStaticHeader::ReadFromXMLSOM(CXMLSOMDocument& xmlDocument)   // 0x005ba610
{
    CParamStaticScreenPiece::ReadFromXMLSOM(xmlDocument); // 0x005b9970

    xmlDocument.GetValueObjectId(CXStr("FrameTemplate"),  // 0x0062b9fc; 0x005c4ff0
                              CXStr("FrameTemplate"),  // 0x0062b9fc
                              (unsigned int&)FrameTemplate);

    ((CXMLSOMDocumentBase*)&xmlDocument)->GetValue(CXStr("TextReference"), TextReference);   // 0x0058c700; 0x0062be04

    HashTable* frameHashTable = (HashTable*)&SavedCursors;
    {
        CopyBack guard(frameHashTable, ((CXMLSOMDocumentBase*)&xmlDocument));
        if (((CXMLSOMDocumentBase*)&xmlDocument)->CursorPush()) {   // 0x0058bbd0
          do {
            // Left on purpose (measured, see the note above): the cursor and its node through int*
            int* cursor = (int*)&((CXMLSOMDocumentBase*)&xmlDocument)->Cursor();   // 0x0058b510 (definer returns CXMLSOMCursor&)
            if (*cursor == 0) {
                CXMLSOMNode* p = new CXMLSOMNode();
                *cursor = (int)p;
                p->RefCount = 1;
            }
            cursor = (int*)*cursor;
            if (*cursor == 0) {
                CXMLSOMNode_v** cursorNode = (CXMLSOMNode_v**)&((CXMLSOMDocumentBase*)&xmlDocument)->Cursor();   // 0x0058b510 (definer returns CXMLSOMCursor&)
                if (*cursorNode == 0) {
                    CXMLSOMNode_v* q = new CXMLSOMNode_v();
                    *cursorNode = q;
                    q->RefCount = 1;
                }
                CXMLSOMNode_v* t = *cursorNode;
                if (((CXStr*)(&t->Name))->operator==((unsigned char*)("TextColor")) != 0) {   // 0x0062bcf4
                    TextColor.ReadFromXMLSOM(xmlDocument);
                    goto done;
                }
            }
          } while (((CXMLSOMDocumentBase*)&xmlDocument)->CursorNextSibling());   // 0x0058bdd0
        }
    done: ;
    }
    return true;
}
