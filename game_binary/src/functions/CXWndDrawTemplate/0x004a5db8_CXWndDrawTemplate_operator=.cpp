// 0x004a5db8 CXWndDrawTemplate::operator=
#include "CXStr.h"
#include "CXWndDrawTemplate.h"

// Left on purpose (measured): the buttons and frames are copied by CButtonDrawTemplate's and CTAFrameDraw's
// assignments 0x004a5e69 / 0x004a5f41, still on the stand-ins DisplaySection / Props2_impl: declared out of line in their
// headers, they change the files that copy those classes inline (CButtonTemplate 0x0057eed0, CComboWnd 0x005a1420,
// CSidlManager 0x00599eb0 / 0x0059a330 / 0x0059a5a0). The texture infos are copied field by field: `x = src.x` makes this
// object emit CUITextureInfo's assignment out of line (measured).
struct DisplaySection { DisplaySection* CopyFrom(DisplaySection* src); };   // 0x004a5e69; definer's declaration (?CopyFrom@DisplaySection@@QAEPAU1@PAU1@@Z)
struct Props2_impl { Props2_impl* CopyFrom(Props2_impl* src); };   // 0x004a5f41; definer's declaration (?CopyFrom@Props2_impl@@QAEPAU1@PAU1@@Z)

CXWndDrawTemplate& CXWndDrawTemplate::operator=(const CXWndDrawTemplate& src)   // 0x004a5db8
{
    Name = src.Name;   // 0x00576140
    Background.Valid = src.Background.Valid;
    Background.Name = src.Background.Name;   // 0x00576140
    Background.Width = src.Background.Width;
    Background.Height = src.Background.Height;
    Background.TextureSlot = src.Background.TextureSlot;
    VScrollbar = src.VScrollbar;   // 0x004a5eba
    HScrollbar = src.HScrollbar;   // 0x004a5eba
    ((DisplaySection*)&CloseBox)->CopyFrom((DisplaySection*)&src.CloseBox);   // 0x004a5e69
    ((DisplaySection*)&MinimizeBox)->CopyFrom((DisplaySection*)&src.MinimizeBox);   // 0x004a5e69
    ((DisplaySection*)&TileBox)->CopyFrom((DisplaySection*)&src.TileBox);   // 0x004a5e69
    ((Props2_impl*)&Border)->CopyFrom((Props2_impl*)&src.Border);   // 0x004a5f41
    ((Props2_impl*)&Titlebar)->CopyFrom((Props2_impl*)&src.Titlebar);   // 0x004a5f41
    return *this;
}
