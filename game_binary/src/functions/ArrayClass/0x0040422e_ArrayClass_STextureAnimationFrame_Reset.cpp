#include "CTradeWnd.h"
#include "CItemDisplayWnd.h"
#include "CCharacterSelect.h"
#include "EQPlayer.h"
#include "EQMisc.h"

#include "CTextureAnimation.h"   // STextureAnimationFrame; ArrayClass.h declares Reset

// 0x0040422e ArrayClass<STextureAnimationFrame>::Reset
// The array's clear: its callers clear it, then reuse it:
//   ArrayClass<STextureAnimationFrame>::operator= 0x00404100;
//   CTextureAnimation::Reset 0x004194dd.
// The body is ArrayClass.h's inline dtor's. Named as ArrayClass2's Reset (Mac), which does the same and which ArrayClass2's dtor
// calls; no source names it for ArrayClass. Our earlier name: ClearArray_t::clearArrayPointer.
// Left on purpose: TextureCell is STextureAnimationFrame (CTextureAnimation.h, 0x30 bytes) under the names its
// out-of-line members are linked by -- ??1TextureCell 0x004043e4, ??_ETextureCell 0x0040424b (compiler_generated.txt). Its default
// ctor is STextureAnimationFrame::STextureAnimationFrame 0x004042d6; CTextureAnimation.h's class declares no dtor.
struct TextureCell { char pad[0x30]; ~TextureCell(); };   // the 0x30-byte element: destructor 0x004043e4 (??1TextureCell@@QAE@XZ)
// delete[] calls the compiler-generated ??_ETextureCell@@QAEPAXI@Z (0x0040424b, emitted by this file at /Os -- the original's 75 B form);
template<> void ArrayClass<STextureAnimationFrame>::Reset() { delete[] (TextureCell*)data; data = 0; alloc = 0; count = 0; }   // 0x0040422e
