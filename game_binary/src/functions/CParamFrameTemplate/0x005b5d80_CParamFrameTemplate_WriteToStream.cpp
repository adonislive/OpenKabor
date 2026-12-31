class CMemoryStream;   // the virtual stream parameter (CXMLData.h)
#include "CMemoryStream.h"

// 0x005b5d80 CParamFrameTemplate::WriteToStream (Mac, MMOBUGS EQClasses.h:3193): CParamClass's part (0x005b25f0), then the thirteen
// piece ids and the four overlaps to the stream; then GetStreamSize 0x005b5c60


#pragma optimize("t", on)
#include "CParamFrameTemplate.h"
void CParamFrameTemplate::WriteToStream(CMemoryStream& stream)   // 0x005b5d80
{
    CMemoryStream* dst = &stream;
    CParamClass::WriteToStream(*dst);   // 0x005b25f0 (the base-class member CParamClass::WriteToStream, called directly)
    *(int*)(dst)->Cursor = TopLeft; dst->Cursor += 4;
    *(int*)(dst)->Cursor = Top; dst->Cursor += 4;
    *(int*)(dst)->Cursor = TopRight; dst->Cursor += 4;
    *(int*)(dst)->Cursor = RightTop; dst->Cursor += 4;
    *(int*)(dst)->Cursor = Right; dst->Cursor += 4;
    *(int*)(dst)->Cursor = RightBottom; dst->Cursor += 4;
    *(int*)(dst)->Cursor = BottomRight; dst->Cursor += 4;
    *(int*)(dst)->Cursor = Bottom; dst->Cursor += 4;
    *(int*)(dst)->Cursor = BottomLeft; dst->Cursor += 4;
    *(int*)(dst)->Cursor = LeftTop; dst->Cursor += 4;
    *(int*)(dst)->Cursor = Left; dst->Cursor += 4;
    *(int*)(dst)->Cursor = LeftBottom; dst->Cursor += 4;
    *(int*)(dst)->Cursor = Middle; dst->Cursor += 4;
    *(int*)(dst)->Cursor = OverlapLeft; dst->Cursor += 4;
    *(int*)(dst)->Cursor = OverlapTop; dst->Cursor += 4;
    *(int*)(dst)->Cursor = OverlapRight; dst->Cursor += 4;
    *(int*)(dst)->Cursor = OverlapBottom; dst->Cursor += 4;
    CParamFrameTemplate::GetStreamSize(); // 0x005b5c60
}
#pragma optimize("", on)
