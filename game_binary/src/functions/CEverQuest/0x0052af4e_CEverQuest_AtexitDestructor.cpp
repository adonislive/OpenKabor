extern "C" char CEverQuest_c_tiEmpty[];   // 0x00791450, its own symbol
struct CUITextureInfo { ~CUITextureInfo(); };   // left on purpose: CUITextureInfo.h keeps the destructor implicit (an explicit one there moves CTrackingWnd 0x00437f45, see CListWnd/0x00578a60), so this file declares the out-of-line ??1CUITextureInfo@@QAE@XZ (0x004043e4) it calls

// 0x0052af4e CEverQuest_AtexitDestructor
void CEverQuest_AtexitDestructor() { ((CUITextureInfo*)CEverQuest_c_tiEmpty)->CUITextureInfo::~CUITextureInfo();   /* 0x004043e4 */ }   // 0x0052af4e; 0x00791450
