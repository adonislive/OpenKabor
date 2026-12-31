extern "C" char CAlarmWnd_c_tiEmpty3[];   // 0x00630060, its own symbol
struct CUITextureInfo { ~CUITextureInfo(); };   // left on purpose: CUITextureInfo.h keeps the destructor implicit (an explicit one there moves CTrackingWnd 0x00437f45, see CListWnd/0x00578a60), so this file declares the out-of-line ??1CUITextureInfo@@QAE@XZ (0x004043e4) it calls

void CAlarmWnd_AtexitDestructor3() { ((CUITextureInfo*)CAlarmWnd_c_tiEmpty3)->CUITextureInfo::~CUITextureInfo();   /* 0x004043e4 */ }   // 0x004044bb; 0x00630060
