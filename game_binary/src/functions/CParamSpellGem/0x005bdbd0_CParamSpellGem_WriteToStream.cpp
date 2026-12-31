class CMemoryStream;   // the virtual stream parameter (CXMLData.h)
#include "CMemoryStream.h"

// 0x005bdbd0 CParamSpellGem::WriteToStream (Mac, MMOBUGS EQClasses.h:3447): writes the CParamControl part
// (CParamControl::WriteToStream 0x005bac70), SpellGemDrawTemplate (CParamSpellGemDrawTemplate::WriteToStream 0x005b59a0) and the
// spell icon offsets; then calls GetStreamSize 0x005bdb50 (the result unused)




#pragma optimize("t", on)
#include "CParamSpellGem.h"
void CParamSpellGem::WriteToStream(CMemoryStream& stream)   // 0x005bdbd0
{
    CMemoryStream* buf = &stream;
    this->CParamControl::WriteToStream(*buf);   // 0x005bac70 (the base-class member, called directly)
    SpellGemDrawTemplate.WriteToStream(*buf);

    *(int*)(buf)->Cursor = SpellIconOffsetX;
    buf->Cursor += 4;
    *(int*)(buf)->Cursor = SpellIconOffsetY;
    buf->Cursor += 4;

    CParamSpellGem::GetStreamSize(); // 0x005bdb50
}
#pragma optimize("", on)
