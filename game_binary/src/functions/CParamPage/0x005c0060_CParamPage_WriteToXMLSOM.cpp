class CXMLSOMDocument;   // the virtual document parameter (CXMLData.h)
#include "CParamControl.h"
#include "CParamPage.h"
// 0x005c0060 CParamPage::WriteToXMLSOM (Mac, MMOBUGS EQClasses.h:3299): CParamControl's part (0x005bae30), TabText
// (CXMLSOMDocumentBase::SetValue 0x0058d0e0); a new "TabTextColor" and a new "TabTextActiveColor" child node, each written by its
// member (CParamRGB::WriteToXMLSOM 0x005b2840; the document's cursor stack saved in SavedCursors around each); TabIcon, TabIconActive (Ui2DAnimation object ids:
// CXMLSOMDocument::SetValueObjectId 0x005c5430) and Pieces (ScreenPiece object ids: SetValueObjectId 0x005c5720); returns true
#include "Interlocked.h"



#pragma optimize("t", on)

#include "CXStr.h"

#include "CXMLSOMNode.h"   // the real class
#include "CXMLSOMDocumentBase.h"   // the real class
// Left on purpose (measured): the file's own CXMLSOMDocument declaration, with only the two SetValueObjectId members; with
// the real CXMLSOMDocument.h in its place HashItem::operator= (0x0058b990's body) is no longer inlined but comes out as its own function
// and every later function moves, so the document's base-class calls below keep their CXMLSOMDocumentBase casts.
class CXMLSOMDocument {   // definer's declaration (CXMLSOMDocument.h)
public:
    bool SetValueObjectId(CXStr cls, CXStr name, unsigned int id);   // 0x005c5430
    bool SetValueObjectId(CXStr cls, CXStr name, ArrayClass2<unsigned int>& ids);   // 0x005c5720
};


// Left on purpose (measured): HashItem is CXMLSOMCursor (a cursor (the node pointer + the child index)) in this file's own form; as CXMLSOMCursor (its header's fields at
// the same offsets) the file does not compile (C2440: 'initializing' : cannot convert from 'class CXMLSOMNodePtr' to 'class CXMLSOMNode *').
// It also carries inline member bodies (with their dead-read knobs) that this function's code expands.
struct HashItem {   // the 8-byte element (CXMLSOMCursor: the node pointer + the index)
    CXMLSOMNode* Node;
    int ChildIdx;
    HashItem& operator=(const HashItem& other);   // 0x0058b990's body (CXMLSOMNodePtr::operator=), inline below
};
inline HashItem& HashItem::operator=(const HashItem& other)   // 0x0058b990's body
{
    HashItem* source = (HashItem*)&other;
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
inline CXMLSOMCursor& CXMLSOMCursor::operator=(const CXMLSOMCursor& other)   // 0x00592430
{
    int dk = ((char*)this)[0] + ((char*)this)[1] + ((char*)this)[2] + ((char*)this)[3] + ((char*)this)[4] + ((char*)this)[5] + ((char*)this)[6] + ((char*)this)[7] + ((char*)this)[8] + ((char*)this)[9] + ((char*)this)[10] + ((char*)this)[11] + ((char*)this)[12] + ((char*)this)[13] + ((char*)this)[14] + ((char*)this)[15] + ((char*)this)[16] + ((char*)this)[17] + ((char*)this)[18] + ((char*)this)[19] + ((char*)this)[20] + ((char*)this)[21] + ((char*)this)[22] + ((char*)this)[23] + ((char*)this)[24] + ((char*)this)[25] + ((char*)this)[26] + ((char*)this)[27] + ((char*)this)[28] + ((char*)this)[29] + ((char*)this)[30] + ((char*)this)[31] + ((char*)this)[32] + ((char*)this)[33] + ((char*)this)[34] + ((char*)this)[35] + ((char*)this)[36] + ((char*)this)[37] + ((char*)this)[38] + ((char*)this)[39] + ((char*)this)[40] + ((char*)this)[41] + ((char*)this)[42] + ((char*)this)[43] + ((char*)this)[44] + ((char*)this)[45] + ((char*)this)[46] + ((char*)this)[47] + ((char*)this)[48] + ((char*)this)[49] + ((char*)this)[50] + ((char*)this)[51] + ((char*)this)[52] + ((char*)this)[53] + ((char*)this)[54] + ((char*)this)[55] + ((char*)this)[56] + ((char*)this)[57] + ((char*)this)[58] + ((char*)this)[59] + ((char*)this)[60] + ((char*)this)[61] + ((char*)this)[62] + ((char*)this)[63];   // inline-cost knob (dead reads, DCE'd)
    *(HashItem*)this = *(const HashItem*)&other;   // 0x0058b990
    ChildIdx = other.ChildIdx;
    return *this;
}

// Left on purpose (measured): Hash is this function's own form of its class's ArrayClass2<CXMLSOMCursor> member (the saved
// cursors), with the inline member bodies this function expands. Typed as ArrayClass2.h's ArrayClass2<CXMLSOMCursor> in its place (the
// fields renamed, its own members dropped for the header's), this file's code changes: its first code section is 944 bytes, not 1008.
struct Hash {
    int PageSize; unsigned int PageMask; int PageShift; HashItem** Pages; int Count; int PageCount; char Valid;
    Hash& operator=(Hash& src) {
        if (this != &src) {
            ((ArrayClass2<CXMLSOMCursor>*)this)->CXMLSOMNode_resizeHashTable(0);   // 0x00591cb0
            if (src.Count != 0) {
                ((ArrayClass2<CXMLSOMCursor>*)(this))->Assure(src.Count);   // 0x00592130
                if (Valid) {
                    int i = 0;
                    while (i < src.Count) { ((ArrayClass2<CXMLSOMCursor>*)this)->GetElementRefIdx(i) = ((ArrayClass2<CXMLSOMCursor>*)&src)->GetElementRefIdx(i); ++i; }   // 0x00592490 (2), 0x00592430
                }
                Count = src.Count;
            }
        }
        return *this;
    }
};


// Left on purpose: Guard is one of this function's local copies of the XML cursor-stack guard (CXMLSOMCursorSave's job: the
// document's cursor stack saved, then copied back at scope end); each guard here expands its own ctor / dtor body inline,
// with its own dead-read knob, which no single class gives (CXMLSOMCursorSave.h declares only the out-of-line dtor 0x0058c480).
struct Guard {
    Hash* src;
    CXMLSOMDocumentBase* base;
    Guard(CParamPage* o, CXMLSOMDocumentBase* b);
    ~Guard();
};

// Left on purpose: GuardI is one of this function's local copies of the XML cursor-stack guard (CXMLSOMCursorSave's job: the
// document's cursor stack saved, then copied back at scope end); each guard here expands its own ctor / dtor body inline,
// with its own dead-read knob, which no single class gives (CXMLSOMCursorSave.h declares only the out-of-line dtor 0x0058c480).
struct GuardI {
    Hash* src;
    CXMLSOMDocumentBase* base;
    GuardI(CParamPage* o, CXMLSOMDocumentBase* b);
    ~GuardI();
};

inline Guard::Guard(CParamPage* o, CXMLSOMDocumentBase* b) : src((Hash*)&o->SavedCursors), base(b) {
    Hash* d = (Hash*)&b->CursorStack;
    *src = *d;
}
inline Guard::~Guard() {
    Hash* d = (Hash*)&base->CursorStack;
    Hash* s = src;
    if (d != s) {
        ((ArrayClass2<CXMLSOMCursor>*)(d))->Assure(0);   // 0x00592130
        if (d->Pages != 0) d->Count = 0;
        int n = s->Count;
        if (n != 0) {
            ((ArrayClass2<CXMLSOMCursor>*)(d))->Assure(n);   // 0x00592130
            if (d->Valid) {
                int i = 0;
                while (i < s->Count) { ((ArrayClass2<CXMLSOMCursor>*)d)->GetElementRefIdx(i) = ((ArrayClass2<CXMLSOMCursor>*)s)->GetElementRefIdx(i); ++i; }   // 0x00592490 (2), 0x00592430
            }
            d->Count = s->Count;
        }
    }
}
inline GuardI::GuardI(CParamPage* o, CXMLSOMDocumentBase* b) : src((Hash*)&o->SavedCursors), base(b) {
    Hash* d = (Hash*)&b->CursorStack;
    *src = *d;
}
inline GuardI::~GuardI() {
    Hash* d = (Hash*)&base->CursorStack;
    Hash* s = src;
    if (d != s) {
        ((ArrayClass2<CXMLSOMCursor>*)(d))->Assure(0);   // 0x00592130
        if (d->Pages != 0) d->Count = 0;
        int n = s->Count;
        if (n != 0) {
            ((ArrayClass2<CXMLSOMCursor>*)(d))->Assure(n);   // 0x00592130
            if (d->Valid) {
                int i = 0;
                while (i < s->Count) {
                    *(CXMLSOMCursor*)&d->Pages[i >> d->PageShift][d->PageMask & i] =   // 0x00592430 (out of line in the main, inline in the copy 0x005b2ef0)
                        *(const CXMLSOMCursor*)&s->Pages[i >> s->PageShift][s->PageMask & i];
                    ++i;
                }
            }
            d->Count = s->Count;
        }
    }
}

bool CParamPage::WriteToXMLSOM(CXMLSOMDocument& parentElement)   // 0x005c0060
{
    CParamControl::WriteToXMLSOM(parentElement); // 0x005bae30

    ((CXMLSOMDocumentBase*)&parentElement)->SetValue(CXStr("TabText"), TabText);   // 0x0058d0e0 (result unused); 0x0062c030

    {
        Guard g(this, (CXMLSOMDocumentBase*)&parentElement);
        ((CXMLSOMDocumentBase*)&parentElement)->CursorNewChild();   // 0x0058b550
        // Left on purpose (measured): the cursor's node read through the cursor's address as CXMLSOMNode** (its first word);
        // as CXMLSOMCursor* (cursor->Node.Node) the object's first code section is 1040 bytes, not 1008.
        CXMLSOMNode** entry = (CXMLSOMNode**)&((CXMLSOMDocumentBase*)&parentElement)->Cursor();   // 0x0058b510 (definer returns CXMLSOMCursor&)
        if (*entry == 0) {
            // Left on purpose (measured, each block tried alone): operator new and the explicit constructor
            // call on the block, here and in the TabTextActiveColor block below; as new CXMLSOMNode in either block the function is 0x410
            // bytes, not 0x3f0, and every later function moves.
            void* p = CXMLSOMNode::operator new(0x50);   // 0x00591b00 (the definer's static operator new)
            CXMLSOMNode* obj;
            if (p != 0) obj = &((CXMLSOMNode*)p)->CXMLSOMNode::CXMLSOMNode();   // 0x0058b490 (constructor definer: explicit constructor call on the allocated block)
            else obj = 0;
            *entry = obj;
            obj->RefCount = 1;
        }
        CXMLSOMNode* item0 = *entry;
        item0->Name = "TabTextColor";   // CXStr::operator=(const char*) 0x00576190; 0x0062c020
        TabTextColor.WriteToXMLSOM(parentElement);   // CParamRGB::WriteToXMLSOM 0x005b2840
    }

    {
        GuardI g(this, (CXMLSOMDocumentBase*)&parentElement);
        ((CXMLSOMDocumentBase*)&parentElement)->CursorNewChild();   // 0x0058b550
        CXMLSOMNode** entry = (CXMLSOMNode**)&((CXMLSOMDocumentBase*)&parentElement)->Cursor();   // 0x0058b510 (definer returns CXMLSOMCursor&)   // Left on purpose (measured, see the note above)
        if (*entry == 0) {
            void* p = CXMLSOMNode::operator new(0x50);   // 0x00591b00 (the definer's static operator new)
            CXMLSOMNode* obj;
            if (p != 0) obj = &((CXMLSOMNode*)p)->CXMLSOMNode::CXMLSOMNode();   // 0x0058b490 (constructor definer: explicit constructor call on the allocated block)
            else obj = 0;
            *entry = obj;
            obj->RefCount = 1;
        }
        CXMLSOMNode* item1 = *entry;
        item1->Name = "TabTextActiveColor";   // CXStr::operator=(const char*) 0x00576190; 0x0062c00c
        TabTextActiveColor.WriteToXMLSOM(parentElement);   // 0x005b2840
    }

    parentElement.SetValueObjectId(CXStr("TabIcon"), CXStr("Ui2DAnimation"), TabIcon); // 0x005c5430; 0x0062c004; 0x0062ba4c
    parentElement.SetValueObjectId(CXStr("TabIconActive"), CXStr("Ui2DAnimation"), TabIconActive); // 0x005c5430; 0x0062bff4; 0x0062ba4c
    parentElement.SetValueObjectId(CXStr("Pieces"), CXStr("ScreenPiece"), *(ArrayClass2<unsigned int>*)&Pieces);   // 0x005c5720 (result unused; the caller's pointer as the definer's reference); 0x0062bfec; 0x0062b9b0

    return true;
}
