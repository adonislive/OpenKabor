class CMemoryStream;   // the virtual stream parameter (CXMLData.h)
// 0x005ba150 CParamStaticFrame::ReadFromStream (Mac, MMOBUGS EQClasses.h:3494): CParamStaticScreenPiece's part (0x005b98e0), then
// FrameTemplate from the stream; then GetStreamSize 0x005b9a50. CParamStaticAnimation::ReadFromStream 0x005ba150 (MMOBUGS
// EQClasses.h:3478) is the same code, folded (below)

#pragma optimize("t", on)



#include "CParamStaticFrame.h"
#include "CMemoryStream.h"
// 0x005ba150
void CParamStaticFrame::ReadFromStream(CMemoryStream& stream)   // 0x005ba150 (eqgame kept CParamStaticFrame's copy, in that class's address run 0x005b9f70-0x005ba200; CParamStaticAnimation's is folded into it)
{
    CMemoryStream* a = &stream;
    CParamStaticScreenPiece::ReadFromStream(*a);   // 0x005b98e0 (the base-class member, called directly)
    FrameTemplate = *(int*)(a)->Cursor;
    a->Cursor += 4;
    CParamStaticFrame::GetStreamSize();   // 0x005b9a50 (CParamStaticFrame's GetStreamSize, folded with CParamStaticAnimation's, called directly)
}

#include "CParamStaticAnimation.h"
void CParamStaticAnimation::ReadFromStream(CMemoryStream& stream)   // CParamStaticAnimation vtable 0x005eb1b4 slot 2 = 0x005ba150: the same code, folded into CParamStaticFrame's (compiler_generated.txt fold line)
{
    CMemoryStream* a = &stream;
    CParamStaticScreenPiece::ReadFromStream(*a);   // 0x005b98e0 (the base-class member, called directly)
    Animation = *(int*)(a)->Cursor;
    a->Cursor += 4;
    CParamStaticAnimation::GetStreamSize();   // 0x005b9a50 (called directly)
}
#pragma optimize("", on)
