class CMemoryStream;   // the virtual stream parameter (CXMLData.h)
#include "CMemoryStream.h"
// 0x005bb730 CParamListbox::WriteToStream (Mac, MMOBUGS EQClasses.h:3273): writes the CParamControl part
// (CParamControl::WriteToStream 0x005bac70), the column count, each column (CParamListboxColumn::WriteToStream 0x005bb080), then
// OwnerDraw; then calls GetStreamSize 0x005bb610 (the result unused)
#pragma optimize("t", on)


#include "CParamListbox.h"
void CParamListbox::WriteToStream(CMemoryStream& stream)   // 0x005bb730
{
    CMemoryStream* buf = &stream;
    this->CParamControl::WriteToStream(*buf);   // 0x005bac70 (the base-class member, called directly)
    *(int*)(buf)->Cursor = Columns.Count;
    int i = 0;
    buf->Cursor = buf->Cursor + 4;

    if (Columns.Count > 0) {
        do {
            CParamListboxColumn* elem = &Columns.Pages[i >> Columns.PageShift][Columns.PageMask & i];
            elem->WriteToStream(*buf);
            ++i;
        } while (i < Columns.Count);
    }

    *buf->Cursor = (OwnerDraw != 0) ? 1 : 0;
    buf->Cursor = buf->Cursor + 1;
    CParamListbox::GetStreamSize(); // 0x005bb610
}
