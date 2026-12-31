// CTextureAnimation.h -- shared class header.
// No base. `new 0x4c` (CBuffWindow 0x00408d3a, CContainerWnd 0x00416ae1, CCursorAttachment 0x00418840, ...) + ctor
// 0x00595920; vtable 0x005eb000 has 1 slot (read from the binary: the scalar deleting dtor 0x00595990; 0x005eb004.. are
// CSidlManager vtables). Members: the folder's member-form definers in the class's address range 0x00595920..0x005967c0
// whose callers pass a CTextureAnimation (or untyped) object; names and types are Mac's and MMOBUGS's where they have them (the getters
// and both Draws const, as there), otherwise the definers'. Not declared: the CXStr ctor 0x005959b0 (its definer keeps its own view,
// measured), the piece and texture copy helpers (their files keep stand-ins), functions outside the range.
#ifndef CTEXTUREANIMATION_H
#define CTEXTUREANIMATION_H

#include "CXStr.h"
#include "CXRect.h"
#include "CXSize.h"
#include "CXPoint.h"
#include "CUITextureInfo.h"
#include "ArrayClass.h"
struct CellCore;   // AddFrame's by-value piece: the definer 0x00595d40's local struct (0x24 B)

class STextureAnimationFrame {   // 0x30 bytes: one cell of a CTextureAnimation (MMOBUGS STextureAnimationFrame(CUITexturePiece, unsigned, CXPoint))
public:
    CUITexturePiece Piece;                                          // +0x00  the texture and the part of it to draw (the ctor 0x00595ee0 copies it first)
    unsigned int    Duration;                                       // +0x24  how long the cell shows: AddFrame 0x00595d40 adds it to TotalTime, GetCurFrame 0x00596060 walks the cells by it
    CXPoint         Hotspot;                                        // +0x28  GetHotspot returns the current cell's
    STextureAnimationFrame(CUITexturePiece piece, unsigned int duration, CXPoint hotspot);   // 0x00595ee0 (MMOBUGS)
    STextureAnimationFrame();                                                              // 0x004042d6 (MMOBUGS EQClasses.h:6535; PPC __ct__22STextureAnimationFrameFv)
    STextureAnimationFrame& operator=(const STextureAnimationFrame& src);   // 0x00404347 (out of line in eqgame)
};                                                                  // 0x30 bytes

class CTextureAnimation {   // vtable 0x005eb000 (1 slot)
public:
    CTextureAnimation();                                            // 0x00595920
    virtual ~CTextureAnimation();                                   // slot 0: 0x00595990 (deleting); dtor 0x00595ae0
    CTextureAnimation& operator=(const CTextureAnimation& src);// 0x00404079 (written out: a compiler-generated copy does not give these bytes)
    int AddFrame(const CUITextureInfo* texture, CXRect rect, unsigned int duration, CXPoint hotspot);   // 0x00595b70 (Mac, MMOBUGS; our earlier name: AddCell)
    int AddFrame(CellCore core, unsigned int duration, CXPoint hotspot);      // 0x00595d40 (Mac, MMOBUGS AddFrame(CUITexturePiece, unsigned int, CXPoint); our earlier name: AddTextureCell; the definer's by-value piece, its local struct)
    int AddBlankFrame(unsigned int duration, CXPoint hotspot);                                      // 0x00595f90 (Mac, MMOBUGS; our earlier name: CreateEmptyCell): a frame with an empty texture and a zero rect
    void Reset();                                                             // 0x004194dd (MMOBUGS's list's name; ours: resetTextureAnimationState)
    void SetCurFrame(int);                                                    // 0x00596040 (Mac, MMOBUGS; our earlier name: ResetTimerIfNotBusy)
    int GetCurFrame() const;                                                  // 0x00596060
    CXStr GetName() const;                                                    // 0x005814e0 (the name at +0x04)
    int Draw(CXRect, CXRect, unsigned long, unsigned long) const;             // 0x00596140
    int Draw(CXPoint pt, CXRect clip, unsigned long color, unsigned long flags) const;   // 0x00596270 (the cell's own size from pt)
    CXPoint GetHotspot() const;                                      // 0x005963d0
    void SetCurCell(int);                                                     // 0x00596430
    int Preload();                                                            // 0x00596530 (Mac, MMOBUGS; our earlier name: SLoadAnimationTextures)

    CXStr Name;                                                     // +0x04  GetName 0x005814e0 returns it; Reset 0x004194dd frees it
    ArrayClass<STextureAnimationFrame> Cells;                       // +0x08  the cells, 0x30 bytes each: AddFrame 0x00595d40 appends, GetCurFrame 0x00596060 and Draw 0x00596140 / 0x00596270 index them
    unsigned int TotalTime;                                         // +0x18  the cells' durations added up (AddFrame 0x00595d40); GetCurFrame 0x00596060 takes the clock modulo it
    int   CurCell;                                                  // +0x1C  the cell shown: GetCurFrame returns it, SetCurCell stores it
    unsigned int LastTick;                                          // +0x20  the tick GetCurFrame last measured from
    CXSize Size;                                                    // +0x24  the cell size: the tab, slider and frame code reads cx / cy as the piece width / height
    unsigned char Paused;                                           // +0x2C  GetCurFrame 0x00596060 leaves the cell alone while set (the ctors 0x00595920 / 0x005959b0 and Reset 0x004194dd store 0; nothing else stores it: a behaviour name)
    unsigned char Cycle;                                            // +0x2D  the XML Cycle (CreateTextureAnimationFromSidlAnimation); default 1; while 0 GetCurFrame stops at the last cell
    unsigned char Grid;                                             // +0x2E  the XML Grid: Draw and SetCurCell take a grid cell while set
    unsigned char Vertical;                                         // +0x2F  the XML Vertical: SetCurCell steps the grid by column while set
    int   CellWidth;                                                // +0x30  the XML CellWidth: SetCurCell divides by it
    int   CellHeight;                                               // +0x34  the XML CellHeight
    int   GridCell;                                                 // +0x38  -1 for none; SetCurCell stores it, Draw tests it
    CXRect TexRect;                                                 // +0x3C  the grid cell's rect in the texture: SetCurCell computes it, Draw passes it as the source rect
};                                                                  // 0x4C bytes

// The two Draw overloads' report-once flags: each reports a texture animation with no frame to draw (GetCurFrame < 0) once.
// They sit in one 4-byte container in our data, so each alias reads its byte (see EQMisc.h's container group).
extern "C" unsigned char g_0x00809d78[];
#define g_TextureAnimationDrawReported  (*(char*)((unsigned char*)&g_0x00809d78 + 0x0))   // 0x00809D78  char: Draw 0x00596140 sets it after its one report
#define g_TextureAnimationDraw2Reported (*(char*)((unsigned char*)&g_0x00809d78 + 0x1))   // 0x00809D79  char: the same for Draw 0x00596270

#endif // CTEXTUREANIMATION_H
