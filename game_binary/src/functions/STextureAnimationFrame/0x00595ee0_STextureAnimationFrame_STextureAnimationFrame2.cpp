// 0x00595ee0 STextureAnimationFrame::STextureAnimationFrame(CUITexturePiece, unsigned int, CXPoint) (MMOBUGS): the piece copied
// in, Hotspot built zeroed and then assigned, the by-value piece's name freed at the end.
#include "Interlocked.h"
#include "CXStr.h"
#pragma optimize("t", on)
#include "CTextureAnimation.h"

// 0x00595ee0
STextureAnimationFrame::STextureAnimationFrame(CUITexturePiece piece, unsigned int duration, CXPoint hotspot)
    : Piece(piece)
{
    Duration = duration;
    Hotspot = hotspot;
}

// Left on purpose (measured): the same ctor again under the fold name AddFrame 0x00595d40 calls,
// ??0TextureCell@@QAE@UCellCore@@IHH@Z (compiler_generated.txt). TextureCell is STextureAnimationFrame, CellCore its
// CUITexturePiece, Rect_tc the piece's CXRect and Tail_tc Duration + Hotspot. AddFrame 0x00595d40 passes its CellCore by value through
// CellCore's out-of-line copy ctor 0x00595a70; passing a CUITexturePiece instead needs CUITexturePiece's copy ctor declared out
// of line in CUITextureInfo.h, which changes the link (measured, see 0x00595a70's note). Both definitions compile to the same
// 0x8C bytes.
struct Rect_tc { int f14; int f18; int f1c; int f20; };
struct Tail_tc { int f24; int f28; int f2c; Tail_tc() { f28 = 0; f2c = 0; } };
struct CellCore { char typeVal; char pad[3]; CXStr str; int p3; int p4; int p5; Rect_tc rect; };   // the piece as AddFrame 0x00595d40's by-value cell
struct TextureCell {
    char field0; char pad[3];
    CXStr name;
    int f08; int f0c; int f10;
    Rect_tc rect;
    Tail_tc tail;
    TextureCell(CellCore core, unsigned int p10, int p11, int p12);
};
TextureCell::TextureCell(CellCore core, unsigned int p10, int p11, int p12)
    : field0(core.typeVal), name(core.str), f08(core.p3), f0c(core.p4), f10(core.p5), rect(core.rect)
{ tail.f24 = p10; tail.f28 = p11; tail.f2c = p12; }
#pragma optimize("", on)
