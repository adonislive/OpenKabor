extern "C" char CAlarmWnd_c_tiEmpty6[];   // 0x006300a8, its own symbol
struct CUITextureInfo { ~CUITextureInfo(); };   // left on purpose: CUITextureInfo.h keeps the destructor implicit (an explicit one there moves CTrackingWnd 0x00437f45, see CListWnd/0x00578a60), so this file declares the out-of-line ??1CUITextureInfo@@QAE@XZ (0x004043e4) it calls

void CAlarmWnd_AtexitDestructor6() { ((CUITextureInfo*)CAlarmWnd_c_tiEmpty6)->CUITextureInfo::~CUITextureInfo();   /* 0x004043e4 */ }   // 0x0040457b; 0x006300a8
