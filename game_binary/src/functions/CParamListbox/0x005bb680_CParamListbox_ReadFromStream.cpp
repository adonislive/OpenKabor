class CMemoryStream;   // the virtual stream parameter (CXMLData.h)
#include "CMemoryStream.h"
#include "CParamListbox.h"
// 0x005bb680 CParamListbox::ReadFromStream (Mac, MMOBUGS EQClasses.h:3272): reads the CParamControl part
// (CParamControl::ReadFromStream 0x005babd0) and the column count, sizes Columns to it
// (ArrayClass2<CParamListboxColumn>::Assure 0x005c1720), reads each column (CParamListboxColumn::ReadFromStream 0x005bb010), then
// OwnerDraw; then calls GetStreamSize 0x005bb610 (the result unused)


#pragma optimize("t", on)


static __forceinline bool rdBool_h(char** pp) {
    if (*(*pp)++) return 1;
    return 0;
}


void CParamListbox::ReadFromStream(CMemoryStream& ms)   // 0x005bb680
{
    CMemoryStream* stream = &ms;
    this->CParamControl::ReadFromStream(*stream);   // 0x005babd0 (the base-class member, called directly)
    int newCount = *(int*)(stream)->Cursor;
    stream->Cursor += 4;
    ArrayClass2<CParamListboxColumn>* p = &Columns;
    p->Assure(newCount);   // 0x005c1720
    if (p->Pages) p->Count = newCount;

    int i = 0;
    if (Columns.Count > 0) {
        do {
            CParamListboxColumn* obj = &p->Pages[i >> p->PageShift][i & p->PageMask];
            obj->ReadFromStream(*stream);
            i++;
        } while (i < Columns.Count);
    }

    *(unsigned char*)&OwnerDraw = rdBool_h(&stream->Cursor);   // a byte store on purpose: as a bool assignment the function is 160 bytes, not 176 (a setne; measured)
    CParamListbox::GetStreamSize(); // 0x005bb610
}
