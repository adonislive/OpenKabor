class CMemoryStream;   // the virtual stream parameter (CXMLData.h)
#include "CMemoryStream.h"

// 0x005b5c70 CParamFrameTemplate::ReadFromStream (Mac, MMOBUGS EQClasses.h:3192): CParamClass's part (0x005b25c0), then the thirteen
// piece ids and the four overlaps from the stream; then GetStreamSize 0x005b5c60


#pragma optimize("t", on)
#include "CParamFrameTemplate.h"
void CParamFrameTemplate::ReadFromStream(CMemoryStream& stream)   // 0x005b5c70
{
    CMemoryStream* src = &stream;
    CParamClass::ReadFromStream(*src);   // 0x005b25c0 (the base-class member CParamClass::ReadFromStream, called directly)
    TopLeft = *(int*)(src)->Cursor; src->Cursor += 4;
    Top = *(int*)(src)->Cursor; src->Cursor += 4;
    TopRight = *(int*)(src)->Cursor; src->Cursor += 4;
    RightTop = *(int*)(src)->Cursor; src->Cursor += 4;
    Right = *(int*)(src)->Cursor; src->Cursor += 4;
    RightBottom = *(int*)(src)->Cursor; src->Cursor += 4;
    BottomRight = *(int*)(src)->Cursor; src->Cursor += 4;
    Bottom = *(int*)(src)->Cursor; src->Cursor += 4;
    BottomLeft = *(int*)(src)->Cursor; src->Cursor += 4;
    LeftTop = *(int*)(src)->Cursor; src->Cursor += 4;
    Left = *(int*)(src)->Cursor; src->Cursor += 4;
    LeftBottom = *(int*)(src)->Cursor; src->Cursor += 4;
    Middle = *(int*)(src)->Cursor; src->Cursor += 4;
    OverlapLeft = *(int*)(src)->Cursor; src->Cursor += 4;
    OverlapTop = *(int*)(src)->Cursor; src->Cursor += 4;
    OverlapRight = *(int*)(src)->Cursor; src->Cursor += 4;
    OverlapBottom = *(int*)(src)->Cursor; src->Cursor += 4;
    CParamFrameTemplate::GetStreamSize(); // 0x005b5c60
}
#pragma optimize("", on)
