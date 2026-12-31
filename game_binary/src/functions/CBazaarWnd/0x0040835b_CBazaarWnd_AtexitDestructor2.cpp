extern "C" char CBazaarWnd_c_tiEmpty2[];   // 0x006301b8, its own symbol
struct CUITextureInfo { ~CUITextureInfo(); };   // left on purpose: CUITextureInfo.h keeps the destructor implicit (an explicit one there moves CTrackingWnd 0x00437f45, see CListWnd/0x00578a60), so this file declares the out-of-line ??1CUITextureInfo@@QAE@XZ (0x004043e4) it calls

void CBazaarWnd_AtexitDestructor2() { ((CUITextureInfo*)CBazaarWnd_c_tiEmpty2)->CUITextureInfo::~CUITextureInfo();   /* 0x004043e4 */ }   // 0x0040835b; 0x006301b8
