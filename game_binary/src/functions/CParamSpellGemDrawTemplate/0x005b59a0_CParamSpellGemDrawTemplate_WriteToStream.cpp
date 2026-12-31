class CMemoryStream;   // the virtual stream parameter (CXMLData.h)
#include "CMemoryStream.h"

// 0x005b59a0 CParamSpellGemDrawTemplate::WriteToStream (Mac, MMOBUGS EQClasses.h:3463): CParamClass's part (0x005b25f0), then the
// three animation ids to the stream; then GetStreamSize 0x005b5940

#pragma optimize("t", on)

#include "CParamSpellGemDrawTemplate.h"
void CParamSpellGemDrawTemplate::WriteToStream(CMemoryStream& stream)   // 0x005b59a0
{
    CMemoryStream* ds = &stream;
    CParamClass::WriteToStream(*ds);   // 0x005b25f0 (the base-class member CParamClass::WriteToStream, called directly)
    *(int*)(ds)->Cursor = Holder; ds->Cursor += 4;
    *(int*)(ds)->Cursor = Background; ds->Cursor += 4;
    *(int*)(ds)->Cursor = Highlight; ds->Cursor += 4;
    CParamSpellGemDrawTemplate::GetStreamSize();   // 0x005b5940 (qualified = direct)
}
