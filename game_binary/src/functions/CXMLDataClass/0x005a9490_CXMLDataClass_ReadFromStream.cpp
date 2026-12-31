// CXMLDataClass::ReadFromStream (0x005a9490) -- reads the name and the super type (CMemoryStream::GetString 0x005a9330), the two
// indices and the count, and sizes the items (Assure 0x005aac10); then each item: made by the manager
// (slot 1, CXMLParamManager::AllocPtr 0x00596ed0; it stops when that gives none), its size skipped, read by its own
// ReadFromStream (CXMLData slot 2) and marked set
// (Mac, MMOBUGS EQClasses.h:4766 void ReadFromStream(CMemoryStream&, CXMLDataManager&))
#pragma optimize("t", on)
#include "CXMLDataClass.h"
#include "CMemoryStream.h"
#include "CXMLDataManager.h"   // AllocPtr (slot 1)
void CXMLDataClass::ReadFromStream(CMemoryStream& stream, CXMLDataManager& mgr)   // 0x005a9490
{
    CMemoryStream* dataStream = &stream;
    CXMLDataManager* parent = &mgr;
    dataStream->GetString(Name);        // 0x005a9330
    dataStream->GetString(SuperType);   // 0x005a9330
    ArrayClass2<CXMLDataPtr>* p = &Items;
    ClassIdx = *(int*)dataStream->Cursor;
    dataStream->Cursor += 4;
    SuperIdx = *(int*)dataStream->Cursor;
    dataStream->Cursor += 4;
    int count = *(int*)dataStream->Cursor;
    dataStream->Cursor += 4;
    p->Assure(count);   // 0x005aac10
    if (p->Pages) {
        p->Count = count;
    }
    int i = 0;
    while (i < count) {
        // Source shape: the page and the offset, then ClassIdx, then the slot (the original's order of loads)
        int hi_idx = i >> p->PageShift;
        int lo_off = i & p->PageMask;
        int classIdx = ClassIdx;
        CXMLDataPtr* slot = &p->Pages[hi_idx][lo_off];
        CXMLData* obj = parent->AllocPtr(*slot, classIdx, 0);   // slot 1: CXMLParamManager::AllocPtr 0x00596ed0
        if (!obj) return;
        dataStream->Cursor += 4;         // the item's size (WriteToStream writes its GetStreamSize first)
        obj->ReadFromStream(*dataStream); // slot 2
        slot->IsLeaf = 1;
        obj->GetStreamSize();            // slot 1, its result unused
        i++;
    }
}
#pragma optimize("", on)
