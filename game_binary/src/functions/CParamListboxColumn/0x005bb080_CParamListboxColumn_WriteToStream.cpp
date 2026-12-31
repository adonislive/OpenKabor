class CMemoryStream;   // the virtual stream parameter (CXMLData.h)
#include "CXStr.h"
#include "CMemoryStream.h"

// 0x005bb080 CParamListboxColumn::WriteToStream (Mac, MMOBUGS EQClasses.h:3288): CParamClass's part (0x005b25f0), Header, Heading
// (CMemoryStream::PutString 0x005c4b60), Width, Sortable, DataType; then GetStreamSize 0x005bafe0
#pragma optimize("t", on)



#include "CParamListboxColumn.h"
void CParamListboxColumn::WriteToStream(CMemoryStream& stream)   // 0x005bb080
{
    CMemoryStream* buf = &stream;
    CParamClass::WriteToStream(*buf);   // 0x005b25f0 (the base-class member CParamClass::WriteToStream, called directly)

    *(int*)(buf)->Cursor = Header;
    buf->Cursor += 4;
    buf->PutString(Heading);

    *(int*)(buf)->Cursor = Width;
    buf->Cursor += 4;

    *(char*)(buf)->Cursor = (Sortable != 0);
    buf->Cursor += 1;
    buf->PutString(DataType);

    CParamListboxColumn::GetStreamSize(); // 0x005bafe0
}
#pragma optimize("", on)
