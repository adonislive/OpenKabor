#include "CSpellGemWnd.h"
#include "CTextureAnimation.h"
// 0x005a5cc0 CSpellGemWnd::~CSpellGemWnd (Mac, MMOBUGS; vtable 0x005eb574; our earlier name: CGaugeWnd::~CGaugeWnd): frees textureIcon

typedef char CXWnd_size_check_0x005a5cc0[sizeof(CXWnd) == 0xFC ? 1 : -1];

#pragma optimize("t", on)
// 0x005a5cc0
CSpellGemWnd::~CSpellGemWnd()  // CSpellGemWnd on the header (was the local stub_CGaugeWnd_d_0x005a5cc0 on stub_CXWnd_base_0x005a5cc0, its CXStr stand-in field_178 now the header's CXStr Unknown178)
{
    if (textureIcon) {  // +0x174
        delete textureIcon;   // virtual ~CTextureAnimation (vtable slot 0, the deleting form with 1; 0x005a5cc0)
        textureIcon = 0;
    }
}
#pragma optimize("", on)
