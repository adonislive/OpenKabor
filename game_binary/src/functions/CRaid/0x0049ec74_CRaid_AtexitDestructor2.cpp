extern "C" char CRaid_c_tiEmpty2[];   // 0x0063b3b0, its own symbol
extern int g_0x0063b3a8;   // 0x0063b3a8 (the block; uses below at offsets into it)
struct CUITextureInfo { ~CUITextureInfo(); };   // left on purpose: CUITextureInfo.h keeps the destructor implicit (an explicit one there moves CTrackingWnd 0x00437f45, see CListWnd/0x00578a60), so this file declares the out-of-line ??1CUITextureInfo@@QAE@XZ (0x004043e4) it calls

void CRaid_AtexitDestructor2() { ((CUITextureInfo*)CRaid_c_tiEmpty2)->CUITextureInfo::~CUITextureInfo();   /* 0x004043e4 */ }   // 0x0049ec74; 0x0063b3b0
