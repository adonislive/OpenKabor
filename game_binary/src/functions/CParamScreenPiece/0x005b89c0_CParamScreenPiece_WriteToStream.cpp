class CMemoryStream;   // the virtual stream parameter (CXMLData.h)

// 0x005b89c0 CParamScreenPiece::WriteToStream (Mac, MMOBUGS EQClasses.h:3367): CParamClass's part (0x005b25f0), ScreenID
// (CMemoryStream::PutString 0x005c4b60), Font, RelativePosition, Location, Size, the five flags, the four offsets, Text, TextColor; then
// GetStreamSize 0x005b8820

#pragma optimize("", on)
#pragma optimize("t", on)

#include "CXStr.h"
#include "CMemoryStream.h"




#include "CParamScreenPiece.h"
void CParamScreenPiece::WriteToStream(CMemoryStream& ms)   // 0x005b89c0
{
    CMemoryStream* stream = &ms;
    CParamClass::WriteToStream(*stream);   // 0x005b25f0 (CParamClass.h's member)
    stream->PutString(ScreenID);

    *(int*)stream->Cursor = Font;
    stream->Cursor += 4;

    *stream->Cursor = (RelativePosition != 0) ? 1 : 0;
    stream->Cursor += 1;

    Location.WriteToStream(*stream);
    Size.WriteToStream(*stream);

    *stream->Cursor = (AutoStretch != 0) ? 1 : 0;
    stream->Cursor += 1;
    *stream->Cursor = (TopAnchorToTop != 0) ? 1 : 0;
    stream->Cursor += 1;
    *stream->Cursor = (LeftAnchorToLeft != 0) ? 1 : 0;
    stream->Cursor += 1;
    *stream->Cursor = (BottomAnchorToTop != 0) ? 1 : 0;
    stream->Cursor += 1;
    *stream->Cursor = (RightAnchorToLeft != 0) ? 1 : 0;
    stream->Cursor += 1;

    *(int*)stream->Cursor = TopAnchorOffset;
    stream->Cursor += 4;
    *(int*)stream->Cursor = BottomAnchorOffset;
    stream->Cursor += 4;
    *(int*)stream->Cursor = LeftAnchorOffset;
    stream->Cursor += 4;
    *(int*)stream->Cursor = RightAnchorOffset;
    stream->Cursor += 4;

    stream->PutString(Text);

    TextColor.WriteToStream(*stream);

    CParamScreenPiece::GetStreamSize(); // 0x005b8820
}
