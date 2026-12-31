class CMemoryStream;   // the virtual stream parameter (CXMLData.h)
// 0x005bb010 CParamListboxColumn::ReadFromStream (Mac, MMOBUGS EQClasses.h:3287): CParamClass's part (0x005b25c0), Header, Heading
// (CMemoryStream::GetString 0x005a9330), Width, Sortable, DataType; then GetStreamSize 0x005bafe0
#pragma optimize("t", on)


#include "CMemoryStream.h"
static __forceinline char rdBool_h(CMemoryStream* s) {
    if (*s->Cursor++) return 1;
    return 0;
}


#include "CParamListboxColumn.h"
void CParamListboxColumn::ReadFromStream(CMemoryStream& stream)   // 0x005bb010
{
    CMemoryStream* src = &stream;
    CParamClass::ReadFromStream(*src);   // 0x005b25c0 (the base-class member CParamClass::ReadFromStream, called directly)

    Header = *(int*)(src)->Cursor;
    src->Cursor = src->Cursor + 4;

    src->GetString(Heading); // 0x005a9330

    Width = *(int*)(src)->Cursor;
    src->Cursor = src->Cursor + 4;

    Sortable = rdBool_h(src);

    src->GetString(DataType); // 0x005a9330

    CParamListboxColumn::GetStreamSize(); // 0x005bafe0
}
#pragma optimize("", on)
