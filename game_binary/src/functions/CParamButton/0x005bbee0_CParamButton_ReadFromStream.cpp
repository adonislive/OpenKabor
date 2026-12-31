class CMemoryStream;   // the virtual stream parameter (CXMLData.h)
#include "CParamButton.h"
#include "CMemoryStream.h"
// 0x005bbee0 CParamButton::ReadFromStream (Mac, MMOBUGS EQClasses.h:3082): reads the CParamControl part
// (CParamControl::ReadFromStream 0x005babd0), Style_Checkbox, RadioGroup and Text (CMemoryStream::GetString 0x005a9330),
// ButtonDrawTemplate (CParamButtonDrawTemplate::ReadFromStream 0x005b4ca0), SoundPressed, SoundUp, SoundFlyby, then DecalOffset and
// DecalSize (CParamPoint / CParamSize::ReadFromStream 0x005b2950, the one folded copy); then calls GetStreamSize 0x005bbe50 (the
// result unused)






#pragma optimize("t", on)
static __forceinline bool rdBool_h(CMemoryStream* buf) {
    if (*buf->Cursor++) return 1;
    return 0;
}
#pragma optimize("", on)


#pragma optimize("t", on)
void CParamButton::ReadFromStream(CMemoryStream& stream)   // 0x005bbee0
{
    CMemoryStream* buf = &stream;
    this->CParamControl::ReadFromStream(*buf);   // 0x005babd0 (the base-class member, called directly)

    Style_Checkbox = rdBool_h(buf);

    buf->GetString(RadioGroup); // 0x005a9330
    buf->GetString(Text); // 0x005a9330
    ButtonDrawTemplate.ReadFromStream(*buf);
    buf->GetString(SoundPressed); // 0x005a9330
    buf->GetString(SoundUp); // 0x005a9330
    buf->GetString(SoundFlyby); // 0x005a9330
    DecalOffset.ReadFromStream(*buf);
    DecalSize.ReadFromStream(*buf);
    CParamButton::GetStreamSize(); // 0x005bbe50
}
