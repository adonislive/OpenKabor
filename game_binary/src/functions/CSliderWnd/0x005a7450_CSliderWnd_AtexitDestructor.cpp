extern "C" char CSliderWnd_c_tiEmpty[];   // 0x0080a070, its own symbol
#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
struct CUITextureInfo { ~CUITextureInfo(); };   // left on purpose: CUITextureInfo.h keeps the destructor implicit (an explicit one there moves CTrackingWnd 0x00437f45, see CListWnd/0x00578a60), so this file declares the out-of-line ??1CUITextureInfo@@QAE@XZ (0x004043e4) it calls
// 0x005a7450 CSliderWnd_AtexitDestructor: destroys CSliderWnd_c_tiEmpty (~CUITextureInfo 0x004043e4)
void CSliderWnd_AtexitDestructor() { ((CUITextureInfo*)CSliderWnd_c_tiEmpty)->CUITextureInfo::~CUITextureInfo();   /* 0x004043e4 */ }   // 0x005a7450; 0x0080a070
