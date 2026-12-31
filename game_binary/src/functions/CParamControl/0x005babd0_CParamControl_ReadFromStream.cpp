class CMemoryStream;   // the virtual stream parameter (CXMLData.h)
#include "CParamScreenPiece.h"
#include "CMemoryStream.h"
#include "CParamControl.h"
// 0x005babd0 CParamControl::ReadFromStream (Mac, MMOBUGS EQClasses.h:3146): CParamScreenPiece's part (0x005b8880), the four style
// flags, TooltipReference (CMemoryStream::GetString 0x005a9330), DrawTemplate; then GetStreamSize 0x005baba0


#pragma optimize("t", on)
static __forceinline bool rdBool_h(CMemoryStream* s) {
    if (*s->Cursor++) return 1;
    return 0;
}
#pragma optimize("", on)


#pragma optimize("t", on)
// 0x005babd0
void CParamControl::ReadFromStream(CMemoryStream& stream)   // 0x005babd0
{
    CMemoryStream* ds = &stream;
    CParamScreenPiece::ReadFromStream(*ds); // 0x005b8880
    Style_VScroll = rdBool_h(ds);
    Style_HScroll = rdBool_h(ds);
    Style_Transparent = rdBool_h(ds);
    Style_Border = rdBool_h(ds);
    ds->GetString(TooltipReference); // 0x005a9330
    DrawTemplate = *(int*)(ds)->Cursor;
    ds->Cursor += 4;
    CParamControl::GetStreamSize(); // 0x005baba0
}
#pragma optimize("", on)
