// CXMLDataClass::WriteToStream (0x005a9570) -- writes the name and the super type (CMemoryStream::PutString 0x005c4b60), the two
// indices and the count of set items (GetNumLeaf 0x005a93b0); then for each set item its size (CXMLData slot 1) and the item
// (CXMLData slot 3, its WriteToStream); it stops at an item with no data
// (Mac, MMOBUGS EQClasses.h:4767 void WriteToStream(CMemoryStream&))
#pragma optimize("t", on)
#include "CXMLDataClass.h"
#include "CMemoryStream.h"
void CXMLDataClass::WriteToStream(CMemoryStream& stream)   // 0x005a9570
{
    CMemoryStream* buf = &stream;
    buf->PutString(Name);        // 0x005c4b60
    buf->PutString(SuperType);   // 0x005c4b60
    *(int*)buf->Cursor = ClassIdx;
    buf->Cursor += 4;
    *(int*)buf->Cursor = SuperIdx;
    buf->Cursor += 4;
    int count = GetNumLeaf();                       // 0x005a93b0
    *(int*)buf->Cursor = count;
    buf->Cursor += 4;
    for (int i = 0; i < count; i++) {
        int index = Items.PageMask & i;
        int bucket = i >> Items.PageShift;
        CXMLDataPtr* page = Items.Pages[bucket];
        CXMLData* data = page[index].Data;
        if (!data) break;
        if (!page[index].IsLeaf) continue;
        *(int*)buf->Cursor = data->GetStreamSize();   // slot 1: the item's size first
        buf->Cursor += 4;
        data->WriteToStream(*buf);                     // slot 3
    }
}
#pragma optimize("", on)
