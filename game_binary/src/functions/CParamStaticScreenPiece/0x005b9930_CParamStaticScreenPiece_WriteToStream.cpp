class CMemoryStream;   // the virtual stream parameter (CXMLData.h)
#include "CMemoryStream.h"
#include "CParamScreenPiece.h"

// 0x005b9930 CParamStaticScreenPiece::WriteToStream (Mac, MMOBUGS EQClasses.h:3526): CParamScreenPiece's part (0x005b89c0), then
// AutoDraw to the stream; then GetStreamSize 0x005b98d0



#pragma optimize("t", on)
#include "CParamStaticScreenPiece.h"
// 0x005b9930
void CParamStaticScreenPiece::WriteToStream(CMemoryStream& stream)
{
    CMemoryStream* buf = &stream;
    CParamScreenPiece::WriteToStream(*buf); // 0x005b89c0
    *(bool*)buf->Cursor = AutoDraw != 0;
    buf->Cursor = buf->Cursor + 1;
    CParamStaticScreenPiece::GetStreamSize();   // 0x005b98d0
}
#pragma optimize("", on)
