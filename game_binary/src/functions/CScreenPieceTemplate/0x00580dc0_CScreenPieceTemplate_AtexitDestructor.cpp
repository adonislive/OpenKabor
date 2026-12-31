#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
struct CUITextureInfo { ~CUITextureInfo(); };   // left on purpose: CUITextureInfo.h keeps the destructor implicit (an explicit one there moves CTrackingWnd 0x00437f45, see CListWnd/0x00578a60), so this file declares the out-of-line ??1CUITextureInfo@@QAE@XZ (0x004043e4) it calls
extern "C" char CScreenPieceTemplate_c_tiEmpty[];   // 0x00809ce8
// 0x00580dc0 CScreenPieceTemplate_AtexitDestructor
void CScreenPieceTemplate_AtexitDestructor() { ((CUITextureInfo*)((CScreenPieceTemplate_c_tiEmpty)))->CUITextureInfo::~CUITextureInfo();   /* 0x004043e4 */ }   // 0x00580dc0; 0x00809ce8
