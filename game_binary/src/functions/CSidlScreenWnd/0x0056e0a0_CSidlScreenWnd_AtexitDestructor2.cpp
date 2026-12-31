extern "C" char CSidlScreenWnd_c_tiEmpty2[];   // 0x00809970, its own symbol
#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
struct CUITextureInfo { ~CUITextureInfo(); };   // left on purpose: CUITextureInfo.h keeps the destructor implicit (an explicit one there moves CTrackingWnd 0x00437f45, see CListWnd/0x00578a60), so this file declares the out-of-line ??1CUITextureInfo@@QAE@XZ (0x004043e4) it calls
// 0x0056e0a0 CSidlScreenWnd_AtexitDestructor2
void CSidlScreenWnd_AtexitDestructor2() { ((CUITextureInfo*)CSidlScreenWnd_c_tiEmpty2)->CUITextureInfo::~CUITextureInfo();   /* 0x004043e4 */ }   // 0x0056e0a0; 0x00809970
