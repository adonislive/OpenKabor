extern "C" char CConfirmationDialog_c_tiEmpty[];   // 0x006302f0, its own symbol
struct CUITextureInfo { ~CUITextureInfo(); };   // left on purpose: CUITextureInfo.h keeps the destructor implicit (an explicit one there moves CTrackingWnd 0x00437f45, see CListWnd/0x00578a60), so this file declares the out-of-line ??1CUITextureInfo@@QAE@XZ (0x004043e4) it calls

void CConfirmationDialog_AtexitDestructor() { ((CUITextureInfo*)CConfirmationDialog_c_tiEmpty)->CUITextureInfo::~CUITextureInfo();   /* 0x004043e4 */ }   // 0x0041633b; 0x006302f0
