
// 0x0041d171 CGemsGameWnd_~CGemsGameWnd inner (78B, medium) - SEH frame
// 0x0041d171 CGemsGameWnd_~CGemsGameWnd
// on the real class (CGemsGameWnd.h; vtable 0x005e5260). Was: struct Destroyable_171 { virtual ~Destroyable_171(); };
// struct CSidlScreenWnd { virtual ~CSidlScreenWnd(); };  struct g_0x0041d171_class : CSidlScreenWnd { char pad[0xDC8 - 4];
// Destroyable_171* member; ~g_0x0041d171_class(); };  -- the member at +0xDC8 is the header's field_dc8 (CTextureAnimation*)
#include "CGemsGameWnd.h"
#include "CTextureAnimation.h"
CGemsGameWnd::~CGemsGameWnd() {
    if (GemAnim) {
        delete GemAnim;
        GemAnim = 0;
    }
}
