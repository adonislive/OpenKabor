// 0x004042cc: destroys g_EmptyTextureInfo (0x00630030) at exit; 0x004042c0 registers it with atexit.
struct CUITextureInfo { ~CUITextureInfo(); };   // left on purpose: CUITextureInfo.h keeps the destructor implicit (an explicit one there moves CTrackingWnd 0x00437f45, see CListWnd/0x00578a60), so this file declares the out-of-line ??1CUITextureInfo@@QAE@XZ (0x004043e4) it calls

extern "C" CUITextureInfo CUITexturePiece_c_tiEmpty;   // g_EmptyTextureInfo (CEditBaseWnd_data.cpp)
#define g_EmptyTextureInfo CUITexturePiece_c_tiEmpty   // left on purpose: CUITextureInfo.h's alias, repeated here because this file cannot include that header (its own CUITextureInfo above)
void CUITexturePiece_AtexitDestructor() { g_EmptyTextureInfo.CUITextureInfo::~CUITextureInfo();   /* 0x004043e4 */ }   // 0x004042cc
