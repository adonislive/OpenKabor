extern "C" char CAlarmWnd_c_tiEmpty7[];   // 0x006300c0, its own symbol
struct CUITextureInfo { ~CUITextureInfo(); };   // left on purpose: CUITextureInfo.h keeps the destructor implicit (an explicit one there moves CTrackingWnd 0x00437f45, see CListWnd/0x00578a60), so this file declares the out-of-line ??1CUITextureInfo@@QAE@XZ (0x004043e4) it calls

void CAlarmWnd_AtexitDestructor7() { ((CUITextureInfo*)CAlarmWnd_c_tiEmpty7)->CUITextureInfo::~CUITextureInfo();   /* 0x004043e4 */ }   // 0x004045bb; 0x006300c0
