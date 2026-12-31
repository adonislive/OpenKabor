class CMemoryStream;   // the virtual stream parameter (CXMLData.h)
#include "CMemoryStream.h"

// 0x005b80a0 CParamSliderDrawTemplate::ReadFromStream (Mac, MMOBUGS EQClasses.h:3430): CParamClass's part (0x005b25c0), Thumb, then the
// three animation ids from the stream; then GetStreamSize 0x005b8080




#pragma optimize("t", on)
#include "CParamSliderDrawTemplate.h"
void CParamSliderDrawTemplate::ReadFromStream(CMemoryStream& stream)   // 0x005b80a0
{
    CMemoryStream* buf = &stream;
    CParamClass::ReadFromStream(*buf);   // 0x005b25c0 (the base-class member CParamClass::ReadFromStream, called directly)
    Thumb.ReadFromStream(*buf);

    Background = *(int*)(buf)->Cursor;
    buf->Cursor += 4;
    EndCapRight = *(int*)(buf)->Cursor;
    buf->Cursor += 4;
    EndCapLeft = *(int*)(buf)->Cursor;
    buf->Cursor += 4;

    CParamSliderDrawTemplate::GetStreamSize(); // 0x005b8080
}
#pragma optimize("", on)
