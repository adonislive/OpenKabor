class CMemoryStream;   // the virtual stream parameter (CXMLData.h)
#include "CMemoryStream.h"
#include "CParamScreenPiece.h"

#pragma optimize("t", on)
static __forceinline bool rdBool_h(CMemoryStream* s) {
    if (*s->Cursor++) return 1;
    return 0;
}
#pragma optimize("", on)


#pragma optimize("t", on)
#include "CParamStaticScreenPiece.h"
// 0x005b98e0 CParamStaticScreenPiece::ReadFromStream (Mac, MMOBUGS EQClasses.h:3525): CParamScreenPiece's part (0x005b8880), then
// AutoDraw from the stream; then GetStreamSize 0x005b98d0
void CParamStaticScreenPiece::ReadFromStream(CMemoryStream& stream)   // 0x005b98e0
{
    CMemoryStream* p = &stream;
    CParamScreenPiece::ReadFromStream(*p); // 0x005b8880
    AutoDraw = rdBool_h(p);
    CParamStaticScreenPiece::GetStreamSize();   // 0x005b98d0
}
#pragma optimize("", on)
