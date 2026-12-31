class CMemoryStream;   // the virtual stream parameter (CXMLData.h)
#include "CMemoryStream.h"

// 0x005b8100 CParamSliderDrawTemplate::WriteToStream (Mac, MMOBUGS EQClasses.h:3431): CParamClass's part (0x005b25f0), Thumb, then the
// three animation ids to the stream; then GetStreamSize 0x005b8080




#pragma optimize("t", on)
#include "CParamSliderDrawTemplate.h"
void CParamSliderDrawTemplate::WriteToStream(CMemoryStream& stream)   // 0x005b8100
{
    CMemoryStream* buf = &stream;
    CParamClass::WriteToStream(*buf);   // 0x005b25f0 (the base-class member CParamClass::WriteToStream, called directly)
    Thumb.WriteToStream(*buf);

    *(int*)(buf)->Cursor = Background;
    buf->Cursor += 4;
    *(int*)(buf)->Cursor = EndCapRight;
    buf->Cursor += 4;
    *(int*)(buf)->Cursor = EndCapLeft;
    buf->Cursor += 4;

    CParamSliderDrawTemplate::GetStreamSize(); // 0x005b8080
}
#pragma optimize("", on)
