class CXMLSOMDocument;   // the virtual document parameter (CXMLData.h)
#include "CXMLSOMDocumentBase.h"
#include "CParamClass.h"
#include "CParamFrame.h"   // the frames' element (0xE8 bytes; WriteToXMLSOM is its vtable slot 5)
// 0x005b4940 CParamUi2DAnimation::WriteToXMLSOM (Mac, MMOBUGS EQClasses.h:3614): writes the class to the XML document: CParamClass's
// part (0x005b2660), Cycle, Grid, Vertical, CellWidth, CellHeight (CXMLSOMDocumentBase::SetValue 0x0058d370 / 0x0058d2b0); then, with
// the document's cursor stack saved in SavedCursors, a "Frames" child per frame (the first a new child, the rest new siblings) and the
// frame written into it; the cursor stack copied back; returns true


#include "CXMLSOMNode.h"   // the real class

#pragma optimize("ty", on)

#include "CXStr.h"


// Left on purpose (measured): HashTbl_cg is this function's own form of its class's ArrayClass2<CXMLSOMCursor> member (the saved
// cursors), with the inline member bodies this function expands. Typed as ArrayClass2.h's ArrayClass2<CXMLSOMCursor> in its place (the
// fields renamed, its own members dropped for the header's), this file's code changes: its first code section is 752 bytes, not 720.
struct HashTbl_cg {
    int PageSize;
    int PageMask;        // 0x4
    int PageShift;       // 0x8
    CXMLSOMCursor** Pages;   // 0xc
    int Count;       // 0x10
    int PageCount;
    char Valid;       // 0x18
    HashTbl_cg() {}
    HashTbl_cg& operator=(const HashTbl_cg& other);   // 0x00592040's body (ArrayClass2<CXMLSOMCursor>::operator=), inline below ObjRef_cg
    HashTbl_cg(int cap) { int dsum = ((char*)this)[0] + ((char*)this)[1] + ((char*)this)[2] + ((char*)this)[3] + ((char*)this)[4] + ((char*)this)[5] + ((char*)this)[6] + ((char*)this)[7] + ((char*)this)[8] + ((char*)this)[9] + ((char*)this)[10] + ((char*)this)[11] + ((char*)this)[12] + ((char*)this)[13] + ((char*)this)[14] + ((char*)this)[15] + ((char*)this)[16] + ((char*)this)[17] + ((char*)this)[18] + ((char*)this)[19]; ((ArrayClass2<CXStr>*)this)->Init(cap); }   // 0x00592840; dsum = dead reads, the inline-budget knob: both of ArrayClass2.h's inits declined into the out-of-line copy as in the original (measured with 20 reads; 0 to 16 and 24 to 32 give other code)
};


// Left on purpose (measured): ObjRef_cg is CXMLSOMCursor (a cursor (the node pointer + the child index)) in this file's own form,
// carrying 0x00592430's body (CXMLSOMCursor::operator=); with that body as the real member, a file-local inline CXMLSOMCursor::operator=
// (as CXMLSOMNodePtr::operator= below), and the elements as CXMLSOMCursor, the object's first code section is 752 bytes, not 720.
// It also carries inline member bodies that this function's code expands.
struct ObjRef_cg {   // the 8-byte element (CXMLSOMCursor: the node pointer + the index)
    int Node;
    int ChildIdx;
    ObjRef_cg& CursorAssign(const ObjRef_cg& other)   // 0x00592430's body (CXMLSOMCursor::operator=): the node assign + the index
    {
        *(CXMLSOMNodePtr*)this = *(const CXMLSOMNodePtr*)&other;   // 0x0058b990
        ChildIdx = other.ChildIdx;
        return *this;
    }
};
// ~CollGuard_cg = HashTbl_cg::operator= (0x00592040's body) -> ObjRef_cg::CursorAssign (0x00592430's body) ->
// CXMLSOMNodePtr::operator= 0x0058b990, all inline: the out-of-line
// ~CollGuard_cg inlines all three (the binary's 0x005b2ef0); in the main's expansion the knob below makes the last one a
// call (0x0058b990), as the original's.
inline CXMLSOMNodePtr& CXMLSOMNodePtr::operator=(const CXMLSOMNodePtr& other)   // 0x0058b990 (the real member, file-local inline)
{
    CXMLSOMNodePtr* self = this;
    const CXMLSOMNodePtr* source = &other;
    if (self != source) {
        source->Assure();   // 0x0058b250
        CXMLSOMNode* old = self->Node;
        CXMLSOMNode* newObj = source->Node;
        if (old != newObj) {
            if (old) {
                int refcount = old->RefCount;
                refcount--;
                old->RefCount = refcount;
                CXMLSOMNode* obj2 = self->Node;
                int rc = obj2->RefCount;
                if (rc <= 0 && obj2) {
                    obj2->CXMLSOMNode::~CXMLSOMNode();   // 0x004023da
                    CXMLSOMNode::operator delete(obj2);   // 0x00591c40
                }
            }
            CXMLSOMNode* src = source->Node;
            self->Node = src;
            if (src) {
                src->RefCount++;
            }
        }
    }
    return *this;
}
inline HashTbl_cg& HashTbl_cg::operator=(const HashTbl_cg& other)   // 0x00592040's body (ArrayClass2<CXMLSOMCursor>::operator=)
{
    HashTbl_cg* c8 = this;
    HashTbl_cg* src = (HashTbl_cg*)&other;
    if (c8 != src) {
        ((ArrayClass2<CXMLSOMCursor>*)(c8))->Assure(0);   // 0x00592130
        if (c8->Pages != 0)
            c8->Count = 0;
        if (src->Count != 0) {
            ((ArrayClass2<CXMLSOMCursor>*)(c8))->Assure(src->Count);   // 0x00592130
            if (c8->Valid != 0) {
                int j = 0;
                if (src->Count > 0) {
                    do {
                        int msk = src->PageMask;
                        ObjRef_cg* se = (ObjRef_cg*)&src->Pages[j >> src->PageShift][j & msk];
                        ObjRef_cg* de = (ObjRef_cg*)&c8->Pages[j >> c8->PageShift][c8->PageMask & j];
                        de->CursorAssign(*se);   // 0x00592430
                        j++;
                    } while (j < src->Count);
                }
            }
            c8->Count = src->Count;
        }
    }
    return *this;
}

// Left on purpose (measured): CollItem_cg is CXMLSOMNode (a node) in this file's own form; as CXMLSOMNode (its header's fields at
// the same offsets) this function's code changes.
// It also carries inline member bodies that this function's code expands.
struct CollItem_cg {     // 0x50 bytes
    int NodeType;                  // +0x00
    volatile int Name;         // +0x04
    int Value;                  // +0x08
    HashTbl_cg Attributes;           // +0x0c (ends 0x28)
    HashTbl_cg Children;          // +0x28 (ends 0x44)
    int SourceFile;                 // +0x44
    int SourceLine;                 // +0x48
    int RefCount;                 // +0x4c
    void* operator new(unsigned int sz) { return CXMLSOMNode::operator new(sz); }   // 0x00591b00 (the definer, CXMLSOMNode::operator new)
    CollItem_cg() : Name(0), Value(0), Attributes(0x20), Children(0x20)
    {
        SourceFile = 0;
        RefCount = 1;
        NodeType = 0;
        SourceLine = -1;
    }
};



// Left on purpose: this file keeps its own declaration of CParamUi2DAnimation: its frames are flat fields and its saved
// cursors are HashTbl_cg (see the two notes), which CParamUi2DAnimation.h's ArrayClass2 members do not give. Member names as the header.
struct CParamUi2DAnimation : CParamClass {   // the real class, this file's layout view
    bool Cycle, Grid, Vertical;    // 0x20..0x22
    int CellWidth;                 // 0x24
    int CellHeight;                // 0x28
    // Left on purpose (measured): the frames, ArrayClass2<CParamFrame> (0x005b44e0's Frames), as this file's flat fields under the
    // array's own names. As one sub-object -- ArrayClass2<CParamFrame>, or any struct with these seven fields -- the function compiles to 768
    // bytes, not 720 (its reads through the sub-object take other registers).
    int           FramesPageSize;   // 0x2c
    int           FramesPageMask;   // 0x30
    int           FramesPageShift;  // 0x34
    CParamFrame** FramesPages;      // 0x38
    int           FramesCount;      // 0x3c
    int           FramesPageCount;  // 0x40
    bool          FramesValid;      // 0x44
    HashTbl_cg SavedCursors;    // 0x48 (ends 0x64); +0x58 count, +0x60 flag
    virtual bool WriteToXMLSOM(CXMLSOMDocument& targetElement);   // 0x005b4940 slot 5
};

// the guard spans the frame loop: its ctor copies the document's cursor stack into SavedCursors, its dtor copies it back (on the
// normal exit and in the unwind)
// Left on purpose: CollGuard_cg is one of this function's local copies of the XML cursor-stack guard (CXMLSOMCursorSave's job: the
// document's cursor stack saved, then copied back at scope end); each guard here expands its own ctor / dtor body inline,
// with its own dead-read knob, which no single class gives (CXMLSOMCursorSave.h declares only the out-of-line dtor 0x0058c480).
struct CollGuard_cg {
    HashTbl_cg* h48;       // &this->SavedCursors
    CXMLSOMDocumentBase* coll;       // the document
    CollGuard_cg(CParamUi2DAnimation* o, CXMLSOMDocumentBase* c, CXMLSOMDocumentBase* c2) : h48(&o->SavedCursors), coll(c) {
        HashTbl_cg* c8 = (HashTbl_cg*)&c2->CursorStack;   // tgt (source of forward copy)
        if (h48 != c8) {
            ((ArrayClass2<CXMLSOMCursor>*)(h48))->CXMLSOMNode_resizeHashTable(0);
            if (c8->Count != 0) {
                ((ArrayClass2<CXMLSOMCursor>*)(h48))->Assure(c8->Count);   // 0x00592130
                if (h48->Valid) {
                    int i = 0;
                    if (c8->Count > 0) {
                        do {
                            ((ArrayClass2<CXMLSOMCursor>*)h48)->GetElementRefIdx(i).operator=(((ArrayClass2<CXMLSOMCursor>*)c8)->GetElementRefIdx(i));   // 0x00592490 (2), 0x00592430
                            i++;
                        } while (i < c8->Count);
                    }
                }
                h48->Count = c8->Count;
            }
        }
    }
    ~CollGuard_cg() {
        (*(HashTbl_cg*)&coll->CursorStack) = *h48;   // 0x00592040's body inline (the binary's 0x005b2ef0)
    }
};

bool CParamUi2DAnimation::WriteToXMLSOM(CXMLSOMDocument& targetElement)   // 0x005b4940
{
    CParamClass::WriteToXMLSOM(targetElement); // 0x005b2660
    ((CXMLSOMDocumentBase*)&targetElement)->SetValue(CXStr("Cycle"), Cycle);  // Cycle ; 0x0058d370; 0x0062bae4
    ((CXMLSOMDocumentBase*)&targetElement)->SetValue(CXStr("Grid"), Grid);  // Grid ; 0x0058d370; 0x0062badc
    ((CXMLSOMDocumentBase*)&targetElement)->SetValue(CXStr("Vertical"), Vertical);  // Vertical ; 0x0058d370; 0x0062bad0
    ((CXMLSOMDocumentBase*)&targetElement)->SetValue(CXStr("CellWidth"), CellWidth);  // CellWidth ; 0x0058d2b0; 0x0062bac4
    ((CXMLSOMDocumentBase*)&targetElement)->SetValue(CXStr("CellHeight"), CellHeight);  // CellHeight ; 0x0058d2b0; 0x0062bab8

    {
        CollGuard_cg guard(this, (CXMLSOMDocumentBase*)&targetElement, (CXMLSOMDocumentBase*)&targetElement);
        int collectionSize = FramesCount;
        unsigned int idx = 0;
        bool isFirstItem = true;
        if (collectionSize > 0) {
            do {
                if (isFirstItem) {
                    isFirstItem = false;
                    ((CXMLSOMDocumentBase*)&targetElement)->CursorNewChild();   // 0x0058b550
                } else {
                    ((CXMLSOMDocumentBase*)&targetElement)->CursorNewSibling();   // 0x0058b780
                }
                CXMLSOMNodePtr* slot = &((CXMLSOMDocumentBase*)&targetElement)->Cursor().Node;   // 0x0058b510 (its Node)
                if (slot->Node == 0) {
                    CollItem_cg* p = new CollItem_cg();
                    slot->Node = (CXMLSOMNode*)p;
                    p->RefCount = 1;
                }
                CollItem_cg* o = (CollItem_cg*)slot->Node;
                ((CXStr*)&o->Name)->operator=("Frames");  // "Frames" ; 0x00576190; 0x0062bab0

                (&FramesPages[(int)idx >> FramesPageShift][FramesPageMask & idx])->WriteToXMLSOM(targetElement);   // vtable slot 5

                collectionSize = FramesCount;
                idx++;
            } while ((int)idx < collectionSize);
        }
    }
    return 1;
}
#pragma optimize("", on)
