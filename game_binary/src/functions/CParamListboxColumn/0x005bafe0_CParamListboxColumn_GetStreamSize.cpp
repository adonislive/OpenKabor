#include "CParamClass.h"
#include "CMemoryStream.h"

// 0x005bafe0 CParamListboxColumn::GetStreamSize (Mac, MMOBUGS EQClasses.h:3285): CParamClass's size (0x005b25a0) + 4 (Header) +
// Heading's (CMemoryStream::GetStringSize 0x005c4b40) + 5 (Width, Sortable) + DataType's

#pragma optimize("t", on)

#include "CParamListboxColumn.h"
int CParamListboxColumn::GetStreamSize()   // 0x005bafe0
{
    int total = CParamClass::GetStreamSize() + 4; // 0x005b25a0
    total += CMemoryStream::GetStringSize(Heading) + 5;
    return CMemoryStream::GetStringSize(DataType) + total;
}
#pragma optimize("", on)
