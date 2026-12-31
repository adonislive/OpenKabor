extern "C" char EQPlayer_c_tiEmpty[];   // 0x0078c468, its own symbol
extern char g_0x0078c454[];   // 0x0078c454 (the block; uses below at offsets into it)
struct CUITextureInfo { ~CUITextureInfo(); };   // left on purpose: CUITextureInfo.h keeps the destructor implicit (an explicit one there moves CTrackingWnd 0x00437f45, see CListWnd/0x00578a60), so this file declares the out-of-line ??1CUITextureInfo@@QAE@XZ (0x004043e4) it calls

void EQPlayer_AtexitDestructor() { ((CUITextureInfo*)EQPlayer_c_tiEmpty)->CUITextureInfo::~CUITextureInfo();   /* 0x004043e4 */ }   // 0x0051f65e; 0x0078c468
