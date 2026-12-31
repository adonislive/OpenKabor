#define LINK_STEERING_CCheckBoxWnd   // link-steering item, NOT recovered source: see CCheckBoxWnd.h and the steering ctor below
// 0x005c3040 CCheckBoxWnd::CCheckBoxWnd (Mac, MMOBUGS EQClasses.h:1186): builds the CButtonWnd part (CButtonWnd::CButtonWnd 0x00594930),
// adds runtime type 13 (ArrayClass2<int>'s grow written out, its reset 0x00580b70 on a failed allocation), empties Text (CXStr::FreeRep
// 0x00575dc0) and looks like its parent (CXWnd::SetLookLikeParent 0x00574bf0)

#pragma optimize("t", on)


#include "CCheckBoxWnd.h"   // the real class (base CButtonWnd, CXWnd, CXStr)
#include "CXPoint.h"
#include "CXSize.h"


// Left on purpose (measured): the shared stand-in for ArrayClass2<int>'s destructor 0x00580b70 (also called by CListWnd's
// ctor 0x00578a60, 0x005c4ec0 and CXMLSOMDocumentBase::ValidateData 0x00590ce0); t->~ArrayClass2_int() (implicit) here builds 0 of 4
struct HashTable_0x00580b70 { void Destroy(); };
// Link-steering item, NOT recovered source: an unreferenced ctor overload before the real function, so VC6
// emits the vtable and ??_G / ??_E right after it, ahead of the real function, as eqgame has them; /OPT:REF drops it.
CCheckBoxWnd::CCheckBoxWnd(int) : CButtonWnd(0, 0, CXRect(), CXPoint(), CXSize(), 0, 0, 0, 0, 0, 0, 0, 0, 0, 0) {}

// 0x005c3040 CCheckBoxWnd::CCheckBoxWnd
CCheckBoxWnd::CCheckBoxWnd(CXWnd* parent, unsigned int id, CXRect rect, CXPoint pt, CXSize sz, CTextureAnimation* t1, CTextureAnimation* t2, CTextureAnimation* t3, CTextureAnimation* t4, CTextureAnimation* t5, CTextureAnimation* t6, CTextureAnimation* t7, CTextureAnimation* t8, CTextureAnimation* t9, CTextureAnimation* t10)   // Mac's parameters
    : CButtonWnd(parent, id, rect, pt, sz, t1, t2, t3, t4, t5, t6, t7, t8, t9, t10)   // 0x00594930
{
    ArrayClass2_int* t = &RuntimeTypes;   // CXWnd's runtime-type array (+0xAC): the ctor appends type 13 (the inline ArrayClass2 grow below)
    int idx = t->PageTable.Count;
    if (idx >= 0) {
        int newCount = idx + 1;
        if (t->Valid != 0 && newCount > 0) {
            int requiredBuckets = ((newCount - 1) >> t->PageShift) + 1;
            if (requiredBuckets > t->PageTable.PageCount) {
                int** newBuffer = (int**)::operator new(requiredBuckets * 4);  // 0x005c675d
                if (newBuffer == 0) {
                    t->Valid = 0;
                } else {
                    int copyIndex = 0;
                    if (t->PageTable.PageCount > 0) {
                        do {
                            copyIndex++;
                            newBuffer[copyIndex - 1] = t->PageTable.Pages[copyIndex - 1];
                        } while (copyIndex < t->PageTable.PageCount);
                    }
                    int curCount = t->PageTable.PageCount;
                    if (curCount < requiredBuckets) {
                        int** slot = newBuffer + curCount;
                        for (; curCount < requiredBuckets; curCount++, slot++) {
                            int* newBucket = (int*)::operator new(t->PageSize * 4);  // 0x005c675d
                            *slot = newBucket;
                            if (newBucket == 0) {
                                t->Valid = 0;
                                break;
                            }
                        }
                    }
                    if (t->Valid != 0) {
                        ::operator delete(t->PageTable.Pages);  // 0x005c63b3
                        t->PageTable.Pages = newBuffer;
                        t->PageTable.PageCount = requiredBuckets;
                    }
                }
            }
            if (t->Valid == 0) {
                // Left on purpose: 0x00580b70 is ArrayClass2<int>'s reset (its dtor body); ArrayClass2_int declares no
                // such method, so the call goes through the definer's declared name, which dedefine.txt renames to ??1?$ArrayClass2@H@@QAE@XZ.
                ((HashTable_0x00580b70*)(t))->Destroy();   // 0x00580b70
            }
        }
        if (t->Valid != 0) t->PageTable.Count = idx + 1;
        if (t->Valid != 0) {
            t->PageTable.Pages[idx >> t->PageShift][t->PageMask & idx] = 13;
        }
    }

    if (Text.rep != 0) {
        Text.FreeRep(Text.rep); // 0x00575dc0
    }
    Text.rep = 0;
    SetLookLikeParent(); // 0x00574bf0
}
