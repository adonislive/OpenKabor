class CMemoryStream;   // the virtual stream parameter (CXMLData.h)
#include "CMemoryStream.h"

// 0x005bdb70 CParamSpellGem::ReadFromStream (Mac, MMOBUGS EQClasses.h:3446): reads the CParamControl part
// (CParamControl::ReadFromStream 0x005babd0), SpellGemDrawTemplate (CParamSpellGemDrawTemplate::ReadFromStream 0x005b5950) and the
// spell icon offsets; then calls GetStreamSize 0x005bdb50 (the result unused)




#pragma optimize("t", on)
#include "CParamSpellGem.h"
void CParamSpellGem::ReadFromStream(CMemoryStream& stream)   // 0x005bdb70
{
    CMemoryStream* buf = &stream;
    this->CParamControl::ReadFromStream(*buf);   // 0x005babd0 (the base-class member, called directly)
    SpellGemDrawTemplate.ReadFromStream(*buf);

    SpellIconOffsetX = *(int*)(buf)->Cursor;
    buf->Cursor += 4;
    SpellIconOffsetY = *(int*)(buf)->Cursor;
    buf->Cursor += 4;

    CParamSpellGem::GetStreamSize(); // 0x005bdb50
}
#pragma optimize("", on)
