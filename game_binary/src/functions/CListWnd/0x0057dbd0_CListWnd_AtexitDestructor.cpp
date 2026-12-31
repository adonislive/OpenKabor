extern "C" char CListWnd_c_tiEmpty[];   // 0x00809ca0, its own symbol
extern int g_CXStrCacheRefCount;   // 0x00809c7c (the block; uses below at offsets into it)
#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
struct CUITextureInfo { ~CUITextureInfo(); };   // left on purpose: CUITextureInfo.h keeps the destructor implicit (an explicit one there moves CTrackingWnd 0x00437f45, see CListWnd/0x00578a60), so this file declares the out-of-line ??1CUITextureInfo@@QAE@XZ (0x004043e4) it calls
// 0x0057dbd0 CListWnd_AtexitDestructor: destroys CListWnd_c_tiEmpty (0x00809ca0, a CUITextureInfo; ~CUITextureInfo 0x004043e4) at exit
void CListWnd_AtexitDestructor() { ((CUITextureInfo*)CListWnd_c_tiEmpty)->CUITextureInfo::~CUITextureInfo();   /* 0x004043e4 */ }   // 0x0057dbd0; 0x00809ca0
