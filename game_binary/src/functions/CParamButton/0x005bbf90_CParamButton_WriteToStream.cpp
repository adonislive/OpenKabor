class CMemoryStream;   // the virtual stream parameter (CXMLData.h)
#include "CXStr.h"   // first, before any optimize pragma
#include "CMemoryStream.h"
#include "CParamButton.h"

// 0x005bbf90 CParamButton::WriteToStream (Mac, MMOBUGS EQClasses.h:3083): writes the CParamControl part
// (CParamControl::WriteToStream 0x005bac70), Style_Checkbox, RadioGroup and Text (CMemoryStream::PutString 0x005c4b60),
// ButtonDrawTemplate (CParamButtonDrawTemplate::WriteToStream 0x005b4d50), SoundPressed, SoundUp, SoundFlyby, then DecalOffset and
// DecalSize (CParamPoint / CParamSize::WriteToStream 0x005b2aa0, the one folded copy); then calls GetStreamSize 0x005bbe50 (the
// result unused)

#pragma optimize("t", on)

void CParamButton::WriteToStream(CMemoryStream& stream)   // 0x005bbf90
{
    CMemoryStream* buf = &stream;
    this->CParamControl::WriteToStream(*buf);   // 0x005bac70 (the base-class member, called directly)
    *buf->Cursor = (Style_Checkbox != 0);
    buf->Cursor++;
    buf->PutString(RadioGroup);
    buf->PutString(Text);
    ButtonDrawTemplate.WriteToStream(*buf);
    buf->PutString(SoundPressed);
    buf->PutString(SoundUp);
    buf->PutString(SoundFlyby);
    DecalOffset.WriteToStream(*buf);
    DecalSize.WriteToStream(*buf);
    CParamButton::GetStreamSize(); // 0x005bbe50
}
