class CMemoryStream;   // the virtual stream parameter (CXMLData.h)
#include "CMemoryStream.h"
#include "CParamEditbox.h"

// 0x005be7e0 CParamEditbox::WriteToStream (Mac, MMOBUGS EQClasses.h:3163): writes the CParamControl part
// (CParamControl::WriteToStream 0x005bac70), then Style_Multiline; then calls GetStreamSize 0x005be780 (the result unused)



#pragma optimize("t", on)
void CParamEditbox::WriteToStream(CMemoryStream& stream)   // 0x005be7e0
{
    CMemoryStream* buf = &stream;
    this->CParamControl::WriteToStream(*buf);   // 0x005bac70 (the base-class member, called directly)
    *buf->Cursor = (Style_Multiline != 0);
    buf->Cursor++;
    CParamEditbox::GetStreamSize(); // 0x005be780
}
#pragma optimize("", on)
