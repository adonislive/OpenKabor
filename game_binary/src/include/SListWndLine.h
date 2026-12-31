// SListWndLine.h -- shared class header.
// No ctor found in its folder.
// The layout below is from our code: the CListWnd functions that read a line or a cell each declare the
// part they used locally (CListWnd.h only forward-declares SListWndLine); this header names the whole 0x1C / 0x0C bytes.
// The CListWnd line functions read lines and cells on these classes.
#ifndef SLISTWNDLINE_H
#define SLISTWNDLINE_H

#include "CXStr.h"
#include "CXRect.h"
#include "ArrayClass.h"

class SListWndCell {   // 0x0C bytes: one cell of a list line (dtor 0x00579950; copy 0x0057d510)
public:
    int   TextureAnimation;   // +0x00  the cell's icon (AddString 0x005797a0 / SetItemText 0x00579dc0 / GetItemIcon 0x00578f70; 0 for none)
    CXStr Text;               // +0x04  the cell text (SetItemText 0x00579dc0 / GetItemText 0x00578ed0)
    int   Color;              // +0x08  the cell colour (SetItemColor 0x00579eb0 / GetItemColor 0x00578fd0; the cell ctor sets -1)
    ~SListWndCell();          // 0x00579950, out of line (the CListWnd files' delete[] of a line's cells calls it)
};

class SListWndLine {   // 0x1C bytes: one line of a CListWnd (ArrayClass<SListWndLine> Lines; dtor 0x00579760; copy 0x0057d540)
public:
    ArrayClass<SListWndCell> Cells;   // +0x00  the line's cells, one per column (ArrayClass's 0x10 bytes: its valid flag at +0x0C, which the line ctor sets 1)
    unsigned int  Data;               // +0x10  the caller's value: SetItemData 0x00579d70 / GetItemData 0x00578e80; Draw 0x0057b370 treats 0x40000000 as a separator line
    int           Height;             // +0x14  the line's height cache: GetItemHeight 0x0057b6d0 returns it, CalculateLineHeights 0x0057b880 refills it
    unsigned char Selected;           // +0x18  ToggleSel 0x00579b10 / ExtendSel 0x00579be0 / ClearAllSel 0x00579cc0 / ClearSel 0x00579d10; DrawLine 0x0057a830 draws a selected line
    unsigned char Enabled;            // +0x19  EnableLine 0x00579f90 / IsLineEnabled 0x00579f40
    char          pad1A[2];           // +0x1A  padding to the class size
};

#endif // SLISTWNDLINE_H
