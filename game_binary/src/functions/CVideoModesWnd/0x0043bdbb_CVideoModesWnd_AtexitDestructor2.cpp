// Not CVideoModesWnd's chain: a source file of its own with no code left in our binary (its object 0x0063ae90 comes after
// CVideoModesWnd's data and before EQ_3DView's 0x0063aea4; no source names the file), so it keeps the nearest named file's name.
extern "C" char CVideoModesWnd_c_tiEmpty2[];   // 0x0063ae90, its own symbol
extern int g_0x0063ae8c;   // 0x0063ae8c (the block; uses below at offsets into it)
struct CUITextureInfo { ~CUITextureInfo(); };   // left on purpose: CUITextureInfo.h keeps the destructor implicit (an explicit one there moves CTrackingWnd 0x00437f45, see CListWnd/0x00578a60), so this file declares the out-of-line ??1CUITextureInfo@@QAE@XZ (0x004043e4) it calls

void CVideoModesWnd_AtexitDestructor2() { ((CUITextureInfo*)CVideoModesWnd_c_tiEmpty2)->CUITextureInfo::~CUITextureInfo();   /* 0x004043e4 */ }   // 0x0043bdbb; 0x0063ae90
