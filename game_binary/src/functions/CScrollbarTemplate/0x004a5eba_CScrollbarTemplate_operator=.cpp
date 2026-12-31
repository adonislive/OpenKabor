// 0x004a5eba CScrollbarTemplate::operator=
#include "CXStr.h"
#include "CScrollbarTemplate.h"

// Left on purpose (measured): the buttons and frames are copied by CButtonDrawTemplate's and CTAFrameDraw's
// assignments 0x004a5e69 / 0x004a5f41, still on the stand-ins DisplaySection / Props2_impl: declared out of line in their
// headers, they change the files that copy those classes inline (CButtonTemplate 0x0057eed0, CComboWnd 0x005a1420,
// CSidlManager 0x00599eb0 / 0x0059a330 / 0x0059a5a0). The texture infos are copied field by field: `x = src.x` makes this
// object emit CUITextureInfo's assignment out of line (measured).
struct DisplaySection { DisplaySection* CopyFrom(DisplaySection* src); };   // 0x004a5e69; definer's declaration (?CopyFrom@DisplaySection@@QAEPAU1@PAU1@@Z)
struct Props2_impl { Props2_impl* CopyFrom(Props2_impl* src); };   // 0x004a5f41; definer's declaration (?CopyFrom@Props2_impl@@QAEPAU1@PAU1@@Z)

CScrollbarTemplate& CScrollbarTemplate::operator=(const CScrollbarTemplate& src)   // 0x004a5eba
{
    Name = src.Name;   // 0x00576140
    ((DisplaySection*)&UpButton)->CopyFrom((DisplaySection*)&src.UpButton);   // 0x004a5e69
    ((DisplaySection*)&DownButton)->CopyFrom((DisplaySection*)&src.DownButton);   // 0x004a5e69
    ((Props2_impl*)&Thumb)->CopyFrom((Props2_impl*)&src.Thumb);   // 0x004a5f41
    Middle.Valid = src.Middle.Valid;
    Middle.Name = src.Middle.Name;   // 0x00576140
    Middle.Width = src.Middle.Width;
    Middle.Height = src.Middle.Height;
    Middle.TextureSlot = src.Middle.TextureSlot;
    MiddleTint = src.MiddleTint;
    return *this;
}
