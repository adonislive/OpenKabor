extern "C" char EQ_Note_c_tiEmpty[];   // 0x0063de90, its own symbol
extern char g_0x0063dd90;   // 0x0063dd90 (the block; uses below at offsets into it)
struct CUITextureInfo { ~CUITextureInfo(); };   // left on purpose: CUITextureInfo.h keeps the destructor implicit (an explicit one there moves CTrackingWnd 0x00437f45, see CListWnd/0x00578a60), so this file declares the out-of-line ??1CUITextureInfo@@QAE@XZ (0x004043e4) it calls

void EQ_Note_AtexitDestructor() { ((CUITextureInfo*)EQ_Note_c_tiEmpty)->CUITextureInfo::~CUITextureInfo();   /* 0x004043e4 */ }   // 0x004ce534; 0x0063de90
