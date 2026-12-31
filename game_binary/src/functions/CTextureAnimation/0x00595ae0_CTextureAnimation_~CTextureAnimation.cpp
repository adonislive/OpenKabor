// 0x00595ae0 CTextureAnimation::~CTextureAnimation
// The members' inline dtors are the body: the cells array's
// (delete[] -> ??_M 0x005c64b0 + the cell's dtor 0x004043e4 + operator delete 0x005c63b3; then data, alloc, count = 0)
// and the name's. The compiler stores ??_7CTextureAnimation@@6B@ first; 0x00595990 = ??_GCTextureAnimation@@UAEPAXI@Z,
// this file's compiler-generated scalar deleting dtor (compiler_generated.txt).

#include "CTextureAnimation.h"   // in the default state: the inline dtors' copies (~CXStr 0x00402247) are the binary's /Os forms
#pragma optimize("t", on)
// 0x00595ae0
CTextureAnimation::~CTextureAnimation()
{
}
#pragma optimize("", on)

// Link-steering item, NOT recovered source: the old form of this file deleted the cells through the
// external ??1TextureCell@@QAE@XZ (0x004043e4, made by AddFrame 0x00595d40); without that reference the UI
// library loads its members in another order and the 0x00570af0 fold group (CXStr::Empty, ~CGaugeDrawTemplate) comes
// from CSpellGemWnd's copy (measured). Never called (/OPT:REF drops it).
struct TextureCell { char pad[0x30]; ~TextureCell(); };   // AddFrame 0x00595d40's cell (its dtor 0x004043e4)
#pragma inline_depth(0)
void tu_context_00595ae0_1(TextureCell* p) { p->TextureCell::~TextureCell(); }   // Link-steering item, NOT recovered source
#pragma inline_depth()
