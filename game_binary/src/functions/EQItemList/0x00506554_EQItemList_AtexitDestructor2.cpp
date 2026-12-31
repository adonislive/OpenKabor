extern "C" char EQItemList_c_tiEmpty2[];   // 0x0078c0b0, its own symbol
extern int g_0x0078c0a4;   // 0x0078c0a4 (the block; uses below at offsets into it)
struct CUITextureInfo { ~CUITextureInfo(); };   // left on purpose: CUITextureInfo.h keeps the destructor implicit (an explicit one there moves CTrackingWnd 0x00437f45, see CListWnd/0x00578a60), so this file declares the out-of-line ??1CUITextureInfo@@QAE@XZ (0x004043e4) it calls

void EQItemList_AtexitDestructor2() { ((CUITextureInfo*)EQItemList_c_tiEmpty2)->CUITextureInfo::~CUITextureInfo();   /* 0x004043e4 */ }   // 0x00506554; 0x0078c0b0
