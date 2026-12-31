extern "C" char CTextEntryWnd_c_tiEmpty[];   // 0x00630df8, its own symbol
struct CUITextureInfo { ~CUITextureInfo(); };   // left on purpose: CUITextureInfo.h keeps the destructor implicit (an explicit one there moves CTrackingWnd 0x00437f45, see CListWnd/0x00578a60), so this file declares the out-of-line ??1CUITextureInfo@@QAE@XZ (0x004043e4) it calls

void CTextEntryWnd_AtexitDestructor() { ((CUITextureInfo*)CTextEntryWnd_c_tiEmpty)->CUITextureInfo::~CUITextureInfo();   /* 0x004043e4 */ }   // 0x00437c51; 0x00630df8
