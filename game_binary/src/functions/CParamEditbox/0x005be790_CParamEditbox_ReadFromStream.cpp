class CMemoryStream;   // the virtual stream parameter (CXMLData.h)
#include "CMemoryStream.h"
#include "CParamEditbox.h"
// 0x005be790 CParamEditbox::ReadFromStream (Mac, MMOBUGS EQClasses.h:3162): reads the CParamControl part
// (CParamControl::ReadFromStream 0x005babd0), then Style_Multiline; then calls GetStreamSize 0x005be780 (the result unused)

#pragma optimize("t", on)
static __forceinline bool rdBool_h(CMemoryStream* s) {
    if (*s->Cursor++) return 1;
    return 0;
}
#pragma optimize("", on)


#pragma optimize("t", on)
void CParamEditbox::ReadFromStream(CMemoryStream& stream)   // 0x005be790
{
    CMemoryStream* p = &stream;
    this->CParamControl::ReadFromStream(*p);   // 0x005babd0 (the base-class member, called directly)
    Style_Multiline = rdBool_h(p);
    CParamEditbox::GetStreamSize(); // 0x005be780
}
#pragma optimize("", on)
