// Not CSpellBookWnd's chain: a source file of its own with no code left in our binary (its object 0x006306e8 comes after
// CSpellBookWnd's data and before Suite_EQ's 0x00630700; no source names the file), so it keeps the nearest named file's name.
extern "C" char CSpellBookWnd_c_tiEmpty2[];   // 0x006306e8, its own symbol
extern int g_0x006306e0;   // 0x006306e0 (the block; uses below at offsets into it)
struct CUITextureInfo { ~CUITextureInfo(); };   // left on purpose: CUITextureInfo.h keeps the destructor implicit (an explicit one there moves CTrackingWnd 0x00437f45, see CListWnd/0x00578a60), so this file declares the out-of-line ??1CUITextureInfo@@QAE@XZ (0x004043e4) it calls

void CSpellBookWnd_AtexitDestructor2() { ((CUITextureInfo*)CSpellBookWnd_c_tiEmpty2)->CUITextureInfo::~CUITextureInfo();   /* 0x004043e4 */ }   // 0x004357d6; 0x006306e8
