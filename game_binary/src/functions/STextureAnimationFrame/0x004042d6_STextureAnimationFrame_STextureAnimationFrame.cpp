// 0x004042d6 STextureAnimationFrame::STextureAnimationFrame
// MMOBUGS EQClasses.h:6535, PPC __ct__22STextureAnimationFrameFv. Our earlier name: TextureCell::TextureCell (initializeArrayElement).
#include "CTextureAnimation.h"

// Members in order: Piece by CUITexturePiece's default ctor 0x004042ed, Duration = 0, Hotspot by CXPoint() (x = y = 0).
// CUITexturePiece's default ctor 0x004042ed is defined on its stand-in stub_004042ed; dedefine.txt points this call at it.
// The files that construct arrays of these as TextureCell (new TextureCell[n]) reach this ctor by a dedefine.txt rename too.
STextureAnimationFrame::STextureAnimationFrame() : Duration(0) {}   // 0x004042d6
