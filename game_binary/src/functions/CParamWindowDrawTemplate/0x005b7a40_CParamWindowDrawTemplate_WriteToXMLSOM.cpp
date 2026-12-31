class CXMLSOMDocument;   // the virtual document parameter (CXMLData.h)
#include "CParamWindowDrawTemplate.h"
#include "CParamClass.h"
class CXMLSOMDocument {   // the definer's class (CXMLSOMDocument.h: ?SetValueObjectId@CXMLSOMDocument@@QAE_NVCXStr@@0I@Z, 0x005c5430; declared here with only the member this file needs)
public:
    bool SetValueObjectId(CXStr cls, CXStr name, unsigned int id);
};
// 0x005b7a40 CParamWindowDrawTemplate::WriteToXMLSOM (Mac, MMOBUGS EQClasses.h:3629): CParamClass's part (0x005b2660), Background (a
// TextureInfo object id: CXMLSOMDocument::SetValueObjectId 0x005c5430); then a new child node for each of the seven member templates,
// named and written (the document's cursor stack saved in SavedCursors around each); returns true

#pragma optimize("t", on)

#include "CXStr.h"
template<> void ArrayClass2<CXMLSOMCursor>::CXMLSOMNode_resizeHashTable(int);   // 0x00591cb0: name chosen for this project (not attested)

#include "CXMLSOMNode.h"   // the real class
#include "CXMLSOMDocumentBase.h"   // the real class
// Left on purpose (measured): CopyObj is CXMLSOMCursor (a cursor (the node pointer + the child index)) in this file's own form; as CXMLSOMCursor (its header's fields at
// the same offsets) the file does not compile (C2440: 'initializing' : cannot convert from 'class CXMLSOMNodePtr' to 'class CXMLSOMNode *').
// It also carries inline member bodies (with their dead-read knobs) that this function's code expands.
struct CopyObj {   // the 8-byte element (CXMLSOMCursor: the Node pointer + the index)
    CXMLSOMNode* Node;
    int ChildIdx;
    CopyObj& operator=(const CopyObj& other);   // 0x0058b990's body (CXMLSOMNodePtr::operator=), inline below
};
inline CopyObj& CopyObj::operator=(const CopyObj& other)   // 0x0058b990's body
{
    CopyObj* source = (CopyObj*)&other;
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
// CXMLSOMCursor::operator= 0x00592430 under its real name: inline with the by-pointer view's knob; this file's out-of-line copy is
// ??4CXMLSOMCursor (pick-any)
inline CXMLSOMCursor& CXMLSOMCursor::operator=(const CXMLSOMCursor& other)   // 0x00592430
{
    int du = ((const char*)this)[0] + ((const char*)this)[1] + ((const char*)this)[2] + ((const char*)this)[3] + ((const char*)this)[4] + ((const char*)this)[5] + ((const char*)this)[6] + ((const char*)this)[7] + ((const char*)this)[8] + ((const char*)this)[9] + ((const char*)this)[10] + ((const char*)this)[11] + ((const char*)this)[12] + ((const char*)this)[13] + ((const char*)this)[14] + ((const char*)this)[15];   // inline-cost knob (dead reads, DCE'd)
    *(CopyObj*)this = *(const CopyObj*)&other;   // 0x0058b990
    ChildIdx = other.ChildIdx;
    return *this;
}

// Left on purpose (measured): HashTable is this function's form of its class's ArrayClass2<CXMLSOMCursor> member (the saved cursors) for
// a second copy of 0x00592490's body: the const accessor GetElementRefIdx (~HTSyncI's fetches, with its own dead-read knob), beside the
// GetElementRefIdx 0x00592490 specialization below. Its out-of-line copy ?GetElementRefIdx@HashTable@@QBEPAXH@Z carries this name (compiler_generated.txt folds
// it onto 0x00592490). With ~HTSyncI's fetches on GetElementRefIdx instead (that copy's fold line,
// name_va.txt row and dedefine row dropped) this object's code changes and the link gives 0 of 4.
struct HashTable {
    int PageSize;            // 0x00
    unsigned int PageMask; // 0x04
    int PageShift;         // 0x08
    CXMLSOMCursor** Pages;   // 0x0c
    int Count;         // 0x10
    int PageCount;         // 0x14
    char Valid;         // 0x18
    inline void* GetElementRefIdx(int idx) const   // 0x00592490; the same body, const (HTSyncI's fetches; its own knob): calls in the main's ~HTSyncI site, inline in its copy
    {
        int ds = ((const char*)this)[0] + ((const char*)this)[1] + ((const char*)this)[2] + ((const char*)this)[3] + ((const char*)this)[4] + ((const char*)this)[5] + ((const char*)this)[6] + ((const char*)this)[7] + ((const char*)this)[8] + ((const char*)this)[9] + ((const char*)this)[10] + ((const char*)this)[11] + ((const char*)this)[12] + ((const char*)this)[13] + ((const char*)this)[14] + ((const char*)this)[15];   // inline-cost knob (dead reads, DCE'd): see the clear's
        return (void*)&Pages[idx >> PageShift][PageMask & idx];
    }
    void merge_inl(HashTable* src);
};
// 0x00591cb0: name chosen for this project (not attested)
template<> inline void ArrayClass2<CXMLSOMCursor>::CXMLSOMNode_resizeHashTable(int sz)   // 0x00591cb0
{
    int dq = ((const char*)this)[0] + ((const char*)this)[1] + ((const char*)this)[2] + ((const char*)this)[3] + ((const char*)this)[4] + ((const char*)this)[5] + ((const char*)this)[6] + ((const char*)this)[7] + ((const char*)this)[8] + ((const char*)this)[9] + ((const char*)this)[10] + ((const char*)this)[11] + ((const char*)this)[12] + ((const char*)this)[13] + ((const char*)this)[14] + ((const char*)this)[15];   // inline-cost knob (dead reads, DCE'd): measured: with the clear 16, the const fetch 16, the pointer cursor 16 and HTSyncI's ctor 96, the main calls the clear, both fetches and the cursor assign at its ~HTSyncI site, as the original, while the out-of-line ~HTSyncI (0x005b2ef0) inlines them; ~HTSyncD's site then needs no knob (merge_inl's body written in its ctor)
    ((ArrayClass2<CXMLSOMCursor>*)this)->Assure(sz);   // 0x00592130
    if (((HashTable*)this)->Pages)
        ((HashTable*)this)->Count = sz;
}
// ArrayClass2<CXMLSOMCursor>::GetElementRefIdx 0x00592490 under its real name, the view's body as a file-local specialization (direct casts, no
// local), so this file's out-of-line copy is 0x00592490's ?GetElementRefIdx@?$ArrayClass2@VCXMLSOMCursor@@@@QBEAAVCXMLSOMCursor@@H@Z; the
// look-alike above keeps its stand-in name (the measured note above)
template<> inline CXMLSOMCursor& ArrayClass2<CXMLSOMCursor>::GetElementRefIdx(int idx) const   // 0x00592490
{
    int df = ((char*)this)[0] + ((char*)this)[1] + ((char*)this)[2] + ((char*)this)[3] + ((char*)this)[4] + ((char*)this)[5] + ((char*)this)[6] + ((char*)this)[7] + ((char*)this)[8] + ((char*)this)[9] + ((char*)this)[10] + ((char*)this)[11] + ((char*)this)[12] + ((char*)this)[13] + ((char*)this)[14] + ((char*)this)[15] + ((char*)this)[16] + ((char*)this)[17] + ((char*)this)[18] + ((char*)this)[19];   // inline-cost knob (dead reads, DCE'd): 20 (8-32 work): the main declines its 8 sites as eqgame, the guard copies inline
    return ((HashTable*)this)->Pages[idx >> ((HashTable*)this)->PageShift][((HashTable*)this)->PageMask & idx];
}
// ~HTSync = ArrayClass2<CXMLSOMCursor>::operator= 0x00592040 -> CXMLSOMCursor::operator= 0x00592430 -> CopyObj::operator= (0x0058b990's
// body), all inline: its out-of-line copy inlines
// all three (the binary's 0x005b2ef0); the knob below makes the main's five HTSync dtor sites call the array assign out of
// line (0x00592040), as the original's. (HTSyncI / HTSyncD keep their hand forms.)
template<> inline ArrayClass2<CXMLSOMCursor>& ArrayClass2<CXMLSOMCursor>::operator=(const ArrayClass2<CXMLSOMCursor>& other)   // 0x00592040's body, file-local under its real name (its copy folds onto 0x00592040)
{
    int dk = ((char*)this)[0] + ((char*)this)[1] + ((char*)this)[2] + ((char*)this)[3] + ((char*)this)[4] + ((char*)this)[5] + ((char*)this)[6] + ((char*)this)[7] + ((char*)this)[8] + ((char*)this)[9] + ((char*)this)[10] + ((char*)this)[11] + ((char*)this)[12] + ((char*)this)[13] + ((char*)this)[14] + ((char*)this)[15] + ((char*)this)[16] + ((char*)this)[17] + ((char*)this)[18] + ((char*)this)[19] + ((char*)this)[20] + ((char*)this)[21] + ((char*)this)[22] + ((char*)this)[23];   // inline-cost knob (dead reads, DCE'd)
    HashTable* d2 = (HashTable*)this;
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
                        CopyObj* se = (CopyObj*)&s2->Pages[i >> s2->PageShift][s2->PageMask & i];
                        CopyObj* de = (CopyObj*)&d2->Pages[i >> d2->PageShift][d2->PageMask & i];
                        *(CXMLSOMCursor*)de = *(const CXMLSOMCursor*)se;   // 0x00592430
                        i++;
                    } while (i < s2->Count);
                }
            }
            d2->Count = s2->Count;
        }
    }
    return *this;
}



struct DrawHelper {
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5(void* arg);          // vtable +0x14
};

// Left on purpose (measured): the 14 cursor calls (CursorNewChild 0x0058b550, Cursor 0x0058b510) reach the
// document through this empty struct, ((CXMLSOMDocumentBase*)(((TC*)&targetComponent))); cast directly, the build reads 0 of 4
struct TC {
};

// items 1-5: ctor/dtor stay out-of-line calls
// Left on purpose: HTSync is one of this function's local copies of the XML cursor-stack guard (CXMLSOMCursorSave's job: the
// document's cursor stack saved, then copied back at scope end); each guard here expands its own ctor / dtor body inline,
// with its own dead-read knob, which no single class gives (CXMLSOMCursorSave.h declares only the out-of-line dtor 0x0058c480).
// Left on purpose (measured): the guards HTSync / HTSyncI / HTSyncD keep the document in int f[2] (its cursor stack read at + 8); typed (CXMLSOMDocumentBase*, &doc->CursorStack) the object's first code section is 1440 bytes (1344 with the members read through a pointer to the guard), not 1424.
struct HTSync {
    int f[2];
    HTSync(HashTable* s, int d) {
        f[0] = (int)s;
        f[1] = d;
        int* pf = f;
        HashTable* sourceHashTable = (HashTable*)pf[0];
        HashTable* destHashTable = (HashTable*)(pf[1] + 8);   // Left on purpose (measured, see the note above the guards): the document at + 8
        ((ArrayClass2<CXMLSOMCursor>*)(sourceHashTable))->operator=(*(ArrayClass2<CXMLSOMCursor>*)(destHashTable));   // 0x00592040
    }
    ~HTSync() {
        int* pf = f;
        HashTable* sourceHashTable = (HashTable*)pf[0];
        HashTable* destHashTable = (HashTable*)(pf[1] + 8);   // Left on purpose (measured, see the note above the guards): the document at + 8
        *(ArrayClass2<CXMLSOMCursor>*)destHashTable = *(ArrayClass2<CXMLSOMCursor>*)sourceHashTable;   // 0x00592040's body (the real operator= below; out of line in the main, inline in the copy 0x005b2ef0)
    }
};

inline void HashTable::merge_inl(HashTable* src)
{
    if (this != src) {
        ((ArrayClass2<CXMLSOMCursor>*)this)->CXMLSOMNode_resizeHashTable(0);
        int srcSize = src->Count;
        if (srcSize != 0) {
            ((ArrayClass2<CXMLSOMCursor>*)this)->Assure(srcSize);   // 0x00592130
            if (Valid) {
                int n = src->Count;
                int i = 0;
                if (n > 0) {
                do {
                    ((ArrayClass2<CXMLSOMCursor>*)this)->GetElementRefIdx(i).operator=(((ArrayClass2<CXMLSOMCursor>*)src)->GetElementRefIdx(i));   // 0x00592490 (2), 0x00592430
                    i++;
                } while (i < src->Count);
                }
            }
            Count = src->Count;
        }
    }
}

// item 6 (Border): the ctor calls the inline merge, the dtor writes the array assign out
// Left on purpose: HTSyncI is a local helper of this CParam function for its class's ArrayClass2<CXMLSOMCursor> member (the saved cursors), used around 0x00592490; it goes with that function's own conversion (XML family work).
struct HTSyncI {
    int f[2];
    HTSyncI(HashTable* s, int d) {
        int dc = ((const char*)this)[0] + ((const char*)this)[1] + ((const char*)this)[2] + ((const char*)this)[3] + ((const char*)this)[4] + ((const char*)this)[5] + ((const char*)this)[6] + ((const char*)this)[7] + ((const char*)this)[8] + ((const char*)this)[9] + ((const char*)this)[10] + ((const char*)this)[11] + ((const char*)this)[12] + ((const char*)this)[13] + ((const char*)this)[14] + ((const char*)this)[15] + ((const char*)this)[16] + ((const char*)this)[17] + ((const char*)this)[18] + ((const char*)this)[19] + ((const char*)this)[20] + ((const char*)this)[21] + ((const char*)this)[22] + ((const char*)this)[23] + ((const char*)this)[24] + ((const char*)this)[25] + ((const char*)this)[26] + ((const char*)this)[27] + ((const char*)this)[28] + ((const char*)this)[29] + ((const char*)this)[30] + ((const char*)this)[31] + ((const char*)this)[32] + ((const char*)this)[33] + ((const char*)this)[34] + ((const char*)this)[35] + ((const char*)this)[36] + ((const char*)this)[37] + ((const char*)this)[38] + ((const char*)this)[39] + ((const char*)this)[40] + ((const char*)this)[41] + ((const char*)this)[42] + ((const char*)this)[43] + ((const char*)this)[44] + ((const char*)this)[45] + ((const char*)this)[46] + ((const char*)this)[47] + ((const char*)this)[48] + ((const char*)this)[49] + ((const char*)this)[50] + ((const char*)this)[51] + ((const char*)this)[52] + ((const char*)this)[53] + ((const char*)this)[54] + ((const char*)this)[55] + ((const char*)this)[56] + ((const char*)this)[57] + ((const char*)this)[58] + ((const char*)this)[59] + ((const char*)this)[60] + ((const char*)this)[61] + ((const char*)this)[62] + ((const char*)this)[63] + ((const char*)this)[64] + ((const char*)this)[65] + ((const char*)this)[66] + ((const char*)this)[67] + ((const char*)this)[68] + ((const char*)this)[69] + ((const char*)this)[70] + ((const char*)this)[71] + ((const char*)this)[72] + ((const char*)this)[73] + ((const char*)this)[74] + ((const char*)this)[75] + ((const char*)this)[76] + ((const char*)this)[77] + ((const char*)this)[78] + ((const char*)this)[79] + ((const char*)this)[80] + ((const char*)this)[81] + ((const char*)this)[82] + ((const char*)this)[83] + ((const char*)this)[84] + ((const char*)this)[85] + ((const char*)this)[86] + ((const char*)this)[87] + ((const char*)this)[88] + ((const char*)this)[89] + ((const char*)this)[90] + ((const char*)this)[91] + ((const char*)this)[92] + ((const char*)this)[93] + ((const char*)this)[94] + ((const char*)this)[95];   // inline-cost knob (dead reads, DCE'd; only the main inlines this ctor): see the clear's
        f[0] = (int)s;
        f[1] = d;
        int* pf = f;
        HashTable* sourceHashTable = (HashTable*)pf[0];
        HashTable* destHashTable = (HashTable*)(pf[1] + 8);   // Left on purpose (measured, see the note above the guards): the document at + 8
        sourceHashTable->merge_inl(destHashTable);
    }
    ~HTSyncI() {
        HashTable* s2 = (HashTable*)f[0];   // 0x00592040's body (the generic array-assign form) written in the dtor: the out-of-line copy is the binary's 0x005b2ef0
        HashTable* d2 = (HashTable*)(f[1] + 8);   // Left on purpose (measured, see the note above the guards): the document at + 8
        if (d2 != s2) {
            ((ArrayClass2<CXMLSOMCursor>*)(d2))->CXMLSOMNode_resizeHashTable(0);   // 0x00591cb0's body: Assure(0) + the count reset (a call in the main, inline in the copy)
            if (s2->Count != 0) {
                ((ArrayClass2<CXMLSOMCursor>*)(d2))->Assure(s2->Count);   // 0x00592130
                if (d2->Valid != 0) {
                    int i = 0;
                    if (s2->Count > 0) {
                        do {
                            *(CXMLSOMCursor*)((const HashTable*)d2)->GetElementRefIdx(i) = *(const CXMLSOMCursor*)((const HashTable*)s2)->GetElementRefIdx(i);   // 0x00592490 (2), 0x00592430: calls in the main, inline in the copy
                            i++;
                        } while (i < s2->Count);
                    }
                }
                d2->Count = s2->Count;
            }
        }
    }
};

// item 7 (Titlebar): the merge written out in the ctor, the array assign in the dtor (its clear one inline level deeper)
// Left on purpose: HTSyncD is one of this function's local copies of the XML cursor-stack guard (CXMLSOMCursorSave's job: the
// document's cursor stack saved, then copied back at scope end); each guard here expands its own ctor / dtor body inline,
// with its own dead-read knob, which no single class gives (CXMLSOMCursorSave.h declares only the out-of-line dtor 0x0058c480).
struct HTSyncD {
    int f[2];
    HTSyncD(HashTable* s, int d) {
        f[0] = (int)s;
        f[1] = d;
        int* pf = f;
        HashTable* sourceHashTable = (HashTable*)pf[0];
        HashTable* destHashTable = (HashTable*)(pf[1] + 8);   // Left on purpose (measured, see the note above the guards): the document at + 8
        if (sourceHashTable != destHashTable) {   // merge_inl's body written in the ctor (no nested inline decision at this site)
            ((ArrayClass2<CXMLSOMCursor>*)sourceHashTable)->CXMLSOMNode_resizeHashTable(0);
            int srcSize = destHashTable->Count;
            if (srcSize != 0) {
                ((ArrayClass2<CXMLSOMCursor>*)sourceHashTable)->Assure(srcSize);   // 0x00592130
                if (sourceHashTable->Valid) {
                    int n = destHashTable->Count;
                    int i = 0;
                    if (n > 0) {
                    do {
                        ((ArrayClass2<CXMLSOMCursor>*)sourceHashTable)->GetElementRefIdx(i).operator=(((ArrayClass2<CXMLSOMCursor>*)destHashTable)->GetElementRefIdx(i));   // 0x00592490 (2), 0x00592430
                        i++;
                    } while (i < destHashTable->Count);
                    }
                }
                sourceHashTable->Count = destHashTable->Count;
            }
        }
    }
    ~HTSyncD() {
        int* pf = f;
        HashTable* s2 = (HashTable*)pf[0];   // 0x00592040's body (the generic array-assign form) written in the dtor: the out-of-line copy is the binary's 0x005b2ef0
        HashTable* d2 = (HashTable*)(pf[1] + 8);   // Left on purpose (measured, see the note above the guards): the document at + 8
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
                            ((ArrayClass2<CXMLSOMCursor>*)d2)->GetElementRefIdx(i) = ((ArrayClass2<CXMLSOMCursor>*)s2)->GetElementRefIdx(i);   // 0x00592490 (2), 0x00592430: calls in the main, inline in the copy
                            i++;
                        } while (i < s2->Count);
                    }
                }
                d2->Count = s2->Count;
            }
        }
    }
};


// Left on purpose (measured): the cursor / node reads go through int* (CXMLSOMNodePtr::operator-> inlined: the node made when missing with RefCount 1,
// then its NodeType and Name, CXMLSOMNode.h's +0x00 / +0x04 / +0x4C); typed (CXMLSOMCursor* / CXMLSOMNode*) the object's first code section is 1344 bytes, not 1424.
bool CParamWindowDrawTemplate::WriteToXMLSOM(CXMLSOMDocument& targetComponent)   // 0x005b7a40
{
    CParamClass::WriteToXMLSOM(targetComponent); // 0x005b2660
    targetComponent.SetValueObjectId(CXStr("Background"), CXStr("TextureInfo"), Background); // 0x005c5430; 0x0062bba0; 0x0062ba64

    // ITEM 1 (VSB, sub 0x24)
    {
        HTSync sync((HashTable*)((char*)&SavedCursors), (int)&targetComponent);
        ((CXMLSOMDocumentBase*)(((TC*)&targetComponent)))->CursorNewChild();   // 0x0058b550
        int* item = (int*)&((CXMLSOMDocumentBase*)(((TC*)&targetComponent)))->Cursor();   // 0x0058b510 (definer returns CXMLSOMCursor&)
        ((CXMLSOMNodePtr*)item)->Assure();   // 0x0058b250
        CXMLSOMNode* node = (CXMLSOMNode*)(*item);
        node->Name = "VSBTemplate";   // CXStr::operator=(const char*) 0x00576190; 0x0062bce8
        ((DrawHelper*)((char*)&VSBTemplate))->vf5(&targetComponent);
    }

    // ITEM 2 (HSB, sub 0x188)
    {
        HTSync sync((HashTable*)((char*)&SavedCursors), (int)&targetComponent);
        ((CXMLSOMDocumentBase*)(((TC*)&targetComponent)))->CursorNewChild();   // 0x0058b550
        // Left on purpose (measured): the cursor and its node through int* (see the note above the function)
        int* item = (int*)&((CXMLSOMDocumentBase*)(((TC*)&targetComponent)))->Cursor();   // 0x0058b510 (definer returns CXMLSOMCursor&)
        ((CXMLSOMNodePtr*)item)->Assure();   // 0x0058b250
        CXMLSOMNode* node = (CXMLSOMNode*)(*item);
        node->Name = "HSBTemplate";   // CXStr::operator=(const char*) 0x00576190; 0x0062bcdc
        ((DrawHelper*)((char*)&HSBTemplate))->vf5(&targetComponent);
    }

    // ITEM 3 (CloseBox, sub 0x2ec)
    {
        HTSync sync((HashTable*)((char*)&SavedCursors), (int)&targetComponent);
        ((CXMLSOMDocumentBase*)(((TC*)&targetComponent)))->CursorNewChild();   // 0x0058b550
        int* item = (int*)&((CXMLSOMDocumentBase*)(((TC*)&targetComponent)))->Cursor();   // 0x0058b510 (definer returns CXMLSOMCursor&)
        if (*item == 0) {
            void* p = CXMLSOMNode::operator new(0x50);   // 0x00591b00 (the definer, CXMLSOMNode::operator new)
            int obj;
            if (p != 0) {
                obj = (int)&((CXMLSOMNode*)p)->CXMLSOMNode::CXMLSOMNode();   // 0x0058b490 (the definer's CXMLSOMNode constructor, called explicitly)
            } else {
                obj = 0;
            }
            *item = obj;
            // Left on purpose (measured): the node pointer's count through int (see the note above the function)
            *(int*)(obj + 0x4c) = 1;
        }
        CXMLSOMNode* node = (CXMLSOMNode*)(*item);
        node->Name = "CloseBox";   // CXStr::operator=(const char*) 0x00576190; 0x0062bcd0
        ((DrawHelper*)((char*)&CloseBox))->vf5(&targetComponent);
    }

    // ITEM 4 (MinimizeBox, sub 0x334)
    {
        HTSync sync((HashTable*)((char*)&SavedCursors), (int)&targetComponent);
        ((CXMLSOMDocumentBase*)(((TC*)&targetComponent)))->CursorNewChild();   // 0x0058b550
        int* item = (int*)&((CXMLSOMDocumentBase*)(((TC*)&targetComponent)))->Cursor();   // 0x0058b510 (definer returns CXMLSOMCursor&)
        if (*item == 0) {
            void* p = CXMLSOMNode::operator new(0x50);   // 0x00591b00 (the definer, CXMLSOMNode::operator new)
            int obj;
            if (p != 0) {
                obj = (int)&((CXMLSOMNode*)p)->CXMLSOMNode::CXMLSOMNode();   // 0x0058b490 (the definer's CXMLSOMNode constructor, called explicitly)
            } else {
                obj = 0;
            }
            *item = obj;
            // Left on purpose (measured): the node pointer's count through int (see the note above the function)
            *(int*)(obj + 0x4c) = 1;
        }
        CXMLSOMNode* node = (CXMLSOMNode*)(*item);
        node->Name = "MinimizeBox";   // CXStr::operator=(const char*) 0x00576190; 0x0062bcc4
        ((DrawHelper*)((char*)&MinimizeBox))->vf5(&targetComponent);
    }

    // ITEM 5 (TileBox, sub 0x37c)
    {
        HTSync sync((HashTable*)((char*)&SavedCursors), (int)&targetComponent);
        ((CXMLSOMDocumentBase*)(((TC*)&targetComponent)))->CursorNewChild();   // 0x0058b550
        int* item = (int*)&((CXMLSOMDocumentBase*)(((TC*)&targetComponent)))->Cursor();   // 0x0058b510 (definer returns CXMLSOMCursor&)
        if (*item == 0) {
            void* p = CXMLSOMNode::operator new(0x50);   // 0x00591b00 (the definer, CXMLSOMNode::operator new)
            int obj;
            if (p != 0) {
                obj = (int)&((CXMLSOMNode*)p)->CXMLSOMNode::CXMLSOMNode();   // 0x0058b490 (the definer's CXMLSOMNode constructor, called explicitly)
            } else {
                obj = 0;
            }
            *item = obj;
            // Left on purpose (measured): the node pointer's count through int (see the note above the function)
            *(int*)(obj + 0x4c) = 1;
        }
        CXMLSOMNode* node = (CXMLSOMNode*)(*item);
        node->Name = "TileBox";   // CXStr::operator=(const char*) 0x00576190; 0x0062bcbc
        ((DrawHelper*)((char*)&TileBox))->vf5(&targetComponent);
    }

    // ITEM 6 (Border, sub 0x3c4)
    {
        HTSyncI sync((HashTable*)((char*)&SavedCursors), (int)&targetComponent);
        ((CXMLSOMDocumentBase*)(((TC*)&targetComponent)))->CursorNewChild();   // 0x0058b550
        int* item = (int*)&((CXMLSOMDocumentBase*)(((TC*)&targetComponent)))->Cursor();   // 0x0058b510 (definer returns CXMLSOMCursor&)
        if (*item == 0) {
            void* p = CXMLSOMNode::operator new(0x50);   // 0x00591b00 (the definer, CXMLSOMNode::operator new)
            int obj;
            if (p != 0) {
                obj = (int)&((CXMLSOMNode*)p)->CXMLSOMNode::CXMLSOMNode();   // 0x0058b490 (the definer's CXMLSOMNode constructor, called explicitly)
            } else {
                obj = 0;
            }
            *item = obj;
            // Left on purpose (measured): the node pointer's count through int (see the note above the function)
            *(int*)(obj + 0x4c) = 1;
        }
        CXMLSOMNode* node = (CXMLSOMNode*)(*item);
        node->Name = "Border";   // CXStr::operator=(const char*) 0x00576190; 0x0062bcb4
        ((DrawHelper*)((char*)&Border))->vf5(&targetComponent);
    }

    // ITEM 7 (Titlebar, sub 0x428)
    {
        HTSyncD sync((HashTable*)((char*)&SavedCursors), (int)&targetComponent);
        ((CXMLSOMDocumentBase*)(((TC*)&targetComponent)))->CursorNewChild();   // 0x0058b550
        int* item = (int*)&((CXMLSOMDocumentBase*)(((TC*)&targetComponent)))->Cursor();   // 0x0058b510 (definer returns CXMLSOMCursor&)
        if (*item == 0) {
            void* p = CXMLSOMNode::operator new(0x50);   // 0x00591b00 (the definer, CXMLSOMNode::operator new)
            int obj;
            if (p != 0) {
                obj = (int)&((CXMLSOMNode*)p)->CXMLSOMNode::CXMLSOMNode();   // 0x0058b490 (the definer's CXMLSOMNode constructor, called explicitly)
            } else {
                obj = 0;
            }
            *item = obj;
            // Left on purpose (measured): the node pointer's count through int (see the note above the function)
            *(int*)(obj + 0x4c) = 1;
        }
        CXMLSOMNode* node = (CXMLSOMNode*)(*item);
        node->Name = "Titlebar";   // CXStr::operator=(const char*) 0x00576190; 0x0062bca8
        ((DrawHelper*)((char*)&Titlebar))->vf5(&targetComponent);
    }

    return true;
}
#pragma optimize("", on)
