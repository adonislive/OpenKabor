// CXMLDataManager::WriteToStream (0x005a9dc0) -- writes the enumeration count and each enumeration
// (CXMLEnumInfo::WriteToStream 0x005a9390), the class count (GetNumClass 0x005a9850) and each class
// (CXMLDataClass::WriteToStream 0x005a9570); then GetStreamSize (slot 3, 0x005a9a20; its result unused)
// (Mac, MMOBUGS EQClasses.h:4793 virtual void WriteToStream(CMemoryStream&); vtable slot 5)
#pragma optimize("t", on)
#include "CXMLDataManager.h"
#include "CMemoryStream.h"
// CXMLDataPtr::Free 0x005a9d90 inline here (the header declares it; its body as 0x005a9e60's, the data deleted through its
// virtual dtor), so this object can emit its copy
inline void CXMLDataPtr::Free()   // 0x005a9d90
{
    if (Data) {
        Data->RefCount--;
        if (Data->RefCount == 0) {
            delete Data;
            Data = 0;
        }
    }
}
// Link-steering items, NOT recovered source: eqgame has ??1CXMLDataPtr 0x005a9d50 and Free
// 0x005a9d90 right before this function. VC6 emits a pick-any copy right after the first ordinary function that references
// it, and this object loads before their other emitters (0x005a9e60, 0x005aac10), so these unreferenced helpers make this
// object emit both, in that order, ahead of its main; /OPT:REF drops the helpers
#pragma inline_depth(0)
void tu_context_005a9dc0_1(CXMLDataPtr* p) { p->CXMLDataPtr::~CXMLDataPtr(); }   // Link-steering item, NOT recovered source
void tu_context_005a9dc0_2(CXMLDataPtr* p) { p->Free(); }   // Link-steering item, NOT recovered source
#pragma inline_depth()

void CXMLDataManager::WriteToStream(CMemoryStream& stream)   // 0x005a9dc0
{
    CMemoryStream* buf = &stream;
    int i = 0;
    int count1 = Enums.Count;
    *(int*)buf->Cursor = count1;
    buf->Cursor += 4;
    if (count1 > 0) {
        // Source shape: the enumerations' mask, shift and page table read through local pointers
        int* mask_ref = &Enums.PageMask;
        int* shift_ref = &Enums.PageShift;
        CXMLEnumInfo*** table_ref = &Enums.Pages;
        do {
            int row_idx = i >> *shift_ref;
            unsigned int off_idx = *mask_ref & (unsigned int)i;
            CXMLEnumInfo* row = (*table_ref)[row_idx];
            CXMLEnumInfo* obj = &row[off_idx];
            obj->WriteToStream(*buf);     // 0x005a9390
            ++i;
        } while (i < count1);
    }
    int count2 = GetNumClass();
    i = 0;
    *(int*)buf->Cursor = count2;
    buf->Cursor += 4;
    if (count2 > 0) {
        do {
            CXMLDataClass* cls = &Classes.Pages[i >> Classes.PageShift][i & Classes.PageMask];
            cls->WriteToStream(*buf);   // 0x005a9570
            ++i;
        } while (i < count2);
    }
    GetStreamSize();                         // slot 3
}
