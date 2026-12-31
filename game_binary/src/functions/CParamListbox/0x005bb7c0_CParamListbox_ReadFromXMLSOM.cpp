class CXMLSOMDocument;   // the virtual document parameter (CXMLData.h)
#include "CParamControl.h"
#include "CParamListboxColumn.h"   // the column
// 0x005bb7c0 CParamListbox::ReadFromXMLSOM (Mac, MMOBUGS EQClasses.h:3267): reads the CParamControl part
// (CParamControl::ReadFromXMLSOM 0x005bad10) and empties Columns; then, with the document's cursor stack saved in SavedCursors (the
// guard; copied back at scope end, its dtor's out-of-line copy 0x005b2ef0), steps through the child nodes (CursorPush 0x0058bbd0,
// CursorNextSibling 0x0058bdd0) and reads each "Columns" element into the next column
// (CParamListboxColumn::ReadFromXMLSOM 0x005bb0f0); then OwnerDraw (CXMLSOMDocumentBase::GetValue 0x0058c990); returns true


#pragma optimize("t", on)


#include "CXStr.h"
#include "CXMLSOMCursor.h"
#include "ArrayClass2.h"

#include "CXMLSOMNode.h"   // the real class
#include "CXMLSOMDocument.h"   // the document (its cursor members and CursorStack are CXMLSOMDocumentBase's)

class CParamListbox;

// Left on purpose: Guard is this function's local copy of the cursor-stack guard (ctor: the document's ArrayClass2<CXMLSOMCursor> into
// the class's +0x108 one; dtor: back; the dtor's out-of-line copy is 0x005b2ef0). It reads both arrays as ArrayClass2<CXMLSOMCursor> (the document's by CursorStack),
// and its dtor carries the measured inline-cost knob dsumG (see there); the guard class itself belongs to the XML family.
struct Guard {
    ArrayClass2<CXMLSOMCursor>* dest;   // +0x00
    CXMLSOMDocumentBase*     src;    // +0x04

    // Source shape: the caller computes srcHt before the guard; dest is set inside the ctor (the owner a ctor parameter)
    Guard(ArrayClass2<CXMLSOMCursor>* sh, CXMLSOMDocumentBase* s, CParamListbox* owner);

    ~Guard()
    {
        ArrayClass2<CXMLSOMCursor>* s0 = &src->CursorStack; int dsumG = ((char*)src)[0] + ((char*)src)[1] + ((char*)src)[2] + ((char*)src)[3] + ((char*)src)[4] + ((char*)src)[5] + ((char*)src)[6] + ((char*)src)[7] + ((char*)src)[8] + ((char*)src)[9] + ((char*)src)[10] + ((char*)src)[11] + ((char*)src)[12] + ((char*)src)[13] + ((char*)src)[14] + ((char*)src)[15];   // dsumG = dead reads, the inline-budget knob: ArrayClass2<CXMLSOMCursor>::Reset declined into its out-of-line copy 0x005922d0 as in the original (N=16; 12-20 identical, 8 and 24+ not)

        if (s0 == dest) return;
        s0->Assure(0);   // 0x00592130
        if (s0->Pages != 0) s0->Count = 0;
        int sz = dest->Count;
        if (sz == 0) return;
        if (s0->Valid == 0 || sz <= 0) goto LAB_bba48;
        {
            int newPageCount = ((sz - 1) >> s0->PageShift) + 1;
            if (newPageCount > s0->PageCount) {
                CXMLSOMCursor** newMemory = (CXMLSOMCursor**)::operator new(newPageCount * 4);  // 0x005c675d
                if (newMemory == 0) {
                    s0->Valid = 0;
                    goto LAB_bba3a;
                }
                int ci = 0;
                if (s0->PageCount > 0) {
                    do {
                        ci++;
                        newMemory[ci - 1] = s0->Pages[ci - 1];
                    } while (ci < s0->PageCount);
                }
                int pageCount = s0->PageCount;
                // Source shape: the walker is born after the trip test (inside the if), not before it
                if (pageCount < newPageCount) {
                    for (CXMLSOMCursor** cur = newMemory + pageCount; pageCount < newPageCount; pageCount++, cur++) {
                        CXMLSOMCursor* arr = new CXMLSOMCursor[s0->PageSize];   // 0x005922c0 ??0CXMLSOMCursor (implicit, fold) + 0x0040218e ??1CXMLSOMCursor
                        *cur = arr;
                        if (arr == 0) { s0->Valid = 0; break; }
                    }
                }
                if (s0->Valid != 0) {
                    CXMLSOMCursor** ob = s0->Pages;
                    ::operator delete(ob);  // 0x005c63b3
                    s0->Pages = newMemory;
                    s0->PageCount = newPageCount;
                }
            }
LAB_bba3a: ;
        }
        if (s0->Valid == 0) {
            s0->Reset();   // 0x005922d0
        }
LAB_bba48:
        if (s0->Valid != 0) {
            unsigned int itemIndex = 0;
            ArrayClass2<CXMLSOMCursor>* d = dest;
            while ((int)itemIndex < d->Count) {
                unsigned int jj = itemIndex;
                s0->GetElementRefIdx(itemIndex).operator=(*(CXMLSOMCursor*)&d->Pages[(int)itemIndex >> d->PageShift][d->PageMask & jj]);   // 0x00592490, 0x00592430
                itemIndex = itemIndex + 1;
            }
        }
LAB_bba8f:
        s0->Count = dest->Count;
    }
};

inline void SetCount_e8(ArrayClass2<CParamListboxColumn>* a, int n) { a->Assure(n); if (a->Pages != 0) a->Count = n; }   // ArrayClass2<CParamListboxColumn>::Assure 0x005c1720, then the count
#include "CParamListbox.h"
inline Guard::Guard(ArrayClass2<CXMLSOMCursor>* sh, CXMLSOMDocumentBase* s, CParamListbox* owner)
{

    dest = &owner->SavedCursors;
    src  = s;
    owner->SavedCursors.operator=(*(ArrayClass2<CXMLSOMCursor>*)(sh));   // 0x00592040
}

bool CParamListbox::ReadFromXMLSOM(CXMLSOMDocument& xml)   // 0x005bb7c0
{
    CParamControl::ReadFromXMLSOM(xml); // 0x005bad10

    ArrayClass2<CParamListboxColumn>* it = &Columns;
    SetCount_e8(it, 0);
    ArrayClass2<CXMLSOMCursor>* srcHt = &xml.CursorStack;

    {
        Guard g(srcHt, &xml, this);

        int index = 0;

        if (xml.CursorPush()) {   // 0x0058bbd0

            do {
                CXMLSOMCursor* cur = &xml.Cursor();   // 0x0058b510 (definer returns CXMLSOMCursor&)
                if (cur->Node.Node == 0) {
                    CXMLSOMNode* o = (CXMLSOMNode*)CXMLSOMNode::operator new(0x50);   // 0x00591b00 (the definer, CXMLSOMNode::operator new)
                    o = o ? (CXMLSOMNode*)&o->CXMLSOMNode::CXMLSOMNode() : 0;   // 0x0058b490 (the definer's CXMLSOMNode constructor, called explicitly)
                    cur->Node.Node = o;
                    o->RefCount = 1;
                }
                CXMLSOMNode* n = cur->Node.Node;
                if (n->NodeType == 0) {
                    cur = &xml.Cursor();   // 0x0058b510 (definer returns CXMLSOMCursor&)
                    if (cur->Node.Node == 0) {
                        CXMLSOMNode* o = (CXMLSOMNode*)CXMLSOMNode::operator new(0x50);   // 0x00591b00 (the definer, CXMLSOMNode::operator new)
                        o = o ? (CXMLSOMNode*)&o->CXMLSOMNode::CXMLSOMNode() : 0;   // 0x0058b490 (the definer's CXMLSOMNode constructor, called explicitly)
                        cur->Node.Node = o;
                        o->RefCount = 1;
                    }
                    n = cur->Node.Node;
                    if (n->Name.operator==((unsigned char*)("Columns")) != 0) {   // 0x0062beb0
                        int newItemCount = index + 1;
                        SetCount_e8(it, newItemCount);
                        // Source shape: Pages read through pb (&it->Pages), so it is reloaded after the Count store

                        CParamListboxColumn*** pb = &it->Pages;
                        (*pb)[index >> it->PageShift][it->PageMask & index].ReadFromXMLSOM(xml);   // 0x005bb0f0 (vtable slot 4)
                        index = newItemCount;
                    }
                }
            } while (xml.CursorNextSibling());   // 0x0058bdd0
        }
    }

    xml.GetValue(CXStr("OwnerDraw"), OwnerDraw);   // 0x0058c990; 0x0062bea4
    return 1;
}
#pragma optimize("", on)
