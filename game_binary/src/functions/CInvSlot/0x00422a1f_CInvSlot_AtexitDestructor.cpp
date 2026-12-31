extern "C" char CInvSlot_c_tiEmpty[];   // 0x006304d0, its own symbol
extern int g_0x006304cc;   // 0x006304cc (the block; uses below at offsets into it)
struct CUITextureInfo { ~CUITextureInfo(); };   // left on purpose: CUITextureInfo.h keeps the destructor implicit (an explicit one there moves CTrackingWnd 0x00437f45, see CListWnd/0x00578a60), so this file declares the out-of-line ??1CUITextureInfo@@QAE@XZ (0x004043e4) it calls

void CInvSlot_AtexitDestructor() { ((CUITextureInfo*)CInvSlot_c_tiEmpty)->CUITextureInfo::~CUITextureInfo();   /* 0x004043e4 */ }   // 0x00422a1f; 0x006304d0
