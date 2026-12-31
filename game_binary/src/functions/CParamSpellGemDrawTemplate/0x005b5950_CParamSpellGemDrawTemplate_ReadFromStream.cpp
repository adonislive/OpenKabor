class CMemoryStream;   // the virtual stream parameter (CXMLData.h)
#include "CMemoryStream.h"

// 0x005b5950 CParamSpellGemDrawTemplate::ReadFromStream (Mac, MMOBUGS EQClasses.h:3462): CParamClass's part (0x005b25c0), then the
// three animation ids from the stream; then GetStreamSize 0x005b5940

#pragma optimize("t", on)

#include "CParamSpellGemDrawTemplate.h"
void CParamSpellGemDrawTemplate::ReadFromStream(CMemoryStream& stream)   // 0x005b5950
{
    CMemoryStream* ds = &stream;
    CParamClass::ReadFromStream(*ds);   // 0x005b25c0 (the base-class member CParamClass::ReadFromStream, called directly)
    Holder = *(int*)(ds)->Cursor; ds->Cursor += 4;
    Background = *(int*)(ds)->Cursor; ds->Cursor += 4;
    Highlight = *(int*)(ds)->Cursor; ds->Cursor += 4;
    CParamSpellGemDrawTemplate::GetStreamSize();   // 0x005b5940 (qualified = direct)
}
