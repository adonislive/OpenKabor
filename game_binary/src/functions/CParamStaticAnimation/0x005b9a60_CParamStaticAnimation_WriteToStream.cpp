class CMemoryStream;   // the virtual stream parameter (CXMLData.h)
#include "CMemoryStream.h"

// 0x005b9a60 CParamStaticAnimation::WriteToStream (Mac, MMOBUGS EQClasses.h:3479): CParamStaticScreenPiece's part (0x005b9930), then
// Animation to the stream; then GetStreamSize 0x005b9a50. CParamStaticFrame::WriteToStream 0x005b9a60 (MMOBUGS EQClasses.h:3495) is the
// same code, folded (below)
#pragma optimize("t", on)


#include "CParamStaticAnimation.h"
void CParamStaticAnimation::WriteToStream(CMemoryStream& stream)   // 0x005b9a60
{
    CMemoryStream* buf = &stream;
    CParamStaticScreenPiece::WriteToStream(*buf); // 0x005b9930 (the base-class member, called directly)
    *(int*)(buf)->Cursor = Animation;
    buf->Cursor = buf->Cursor + 4;
    CParamStaticAnimation::GetStreamSize();   // 0x005b9a50
}

#include "CParamStaticFrame.h"
void CParamStaticFrame::WriteToStream(CMemoryStream& stream)   // CParamStaticFrame vtable 0x005eb9b4 slot 3 = 0x005b9a60: the same code, folded (compiler_generated.txt fold line)
{
    CMemoryStream* buf = &stream;
    CParamStaticScreenPiece::WriteToStream(*buf); // 0x005b9930 (the base-class member, called directly)
    *(int*)(buf)->Cursor = FrameTemplate;
    buf->Cursor = buf->Cursor + 4;
    CParamStaticFrame::GetStreamSize();   // 0x005b9a50 (CParamStaticFrame's slot 1: the folded twin)
}
