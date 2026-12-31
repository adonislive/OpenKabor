// 0x0055ba0d Win_AtexitDestructor (our earlier name CEverQuest_AtexitDestructor3)
extern "C" char Win_c_tiEmpty[];   // 0x008063f8, its own symbol
extern int g_0x008063e8;   // 0x008063e8 (the block; uses below at offsets into it)
struct CUITextureInfo { ~CUITextureInfo(); };   // left on purpose: CUITextureInfo.h keeps the destructor implicit (an explicit one there moves CTrackingWnd 0x00437f45, see CListWnd/0x00578a60), so this file declares the out-of-line ??1CUITextureInfo@@QAE@XZ (0x004043e4) it calls

void Win_AtexitDestructor() { ((CUITextureInfo*)Win_c_tiEmpty)->CUITextureInfo::~CUITextureInfo();   /* 0x004043e4 */ }   // 0x0055ba0d; 0x008063f8
