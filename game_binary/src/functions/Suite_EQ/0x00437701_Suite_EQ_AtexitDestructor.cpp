// Suite_EQ's own chain: it ends the module's code, and its object 0x00630700 starts the module's data. This function
// was CSpellBookWnd_AtexitDestructor3 0x00437701, named for the file before it.
extern "C" char Suite_EQ_c_tiEmpty[];   // 0x00630700, its own symbol
extern int g_0x006306e0;   // 0x006306e0 (the block; uses below at offsets into it)
struct CUITextureInfo { ~CUITextureInfo(); };   // left on purpose: CUITextureInfo.h keeps the destructor implicit (an explicit one there moves CTrackingWnd 0x00437f45, see CListWnd/0x00578a60), so this file declares the out-of-line ??1CUITextureInfo@@QAE@XZ (0x004043e4) it calls

void Suite_EQ_AtexitDestructor() { ((CUITextureInfo*)Suite_EQ_c_tiEmpty)->CUITextureInfo::~CUITextureInfo();   /* 0x004043e4 */ }   // 0x00437701; 0x00630700
