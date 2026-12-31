// SListWndColumn.h -- shared class header.
// No base found (the ctor 0x0057a1a0 calls no known class ctor).
// The layout below is from our code: the ctor 0x0057a1a0 and the CListWnd column functions, which each declare
// the part they used locally (CListWnd.h only forward-declares SListWndColumn); the column getters read it on this class
//. CListWnd::AddColumn(text, a, b, c, d, e, f) 0x0057a070 constructs the column as (text, b, a, c, d, e, f).
#ifndef SLISTWNDCOLUMN_H
#define SLISTWNDCOLUMN_H

#include "CXStr.h"
#include "CXRect.h"

class SListWndColumn {   // 0x24 bytes: one column of a CListWnd (ArrayClass<SListWndColumn> Columns; dtor 0x005841e0)
public:
    int   Width;          // +0x00  AddColumn 0x0057a070's b: GetColumnWidth 0x00579090 / SetColumnWidth 0x00579120
    int   MinWidth;       // +0x04  the ctor 0x0057a1a0 sets 10; GetColumnMinWidth 0x00579200 returns it
    CXStr Text;           // +0x08  the heading: AddColumn 0x0057a070's text; GetColumnLabel 0x00579360 returns it
    int   Unknown0C;      // +0x0C  still unknown: the ctor does not write it and no function in our code reads it
    int   Flags;          // +0x10  AddColumn 0x0057a070's c: GetColumnFlags 0x00579030 returns it, GetColumnJustification 0x00579270 its bits 3-4
    int   Unknown14;      // +0x14  still unknown: AddColumn 0x0057a070 stores its d argument here and no function in our code reads it
    int   HeaderTexture;  // +0x18  AddColumn 0x0057a070's a (CreateXWndFromTemplate 0x0059bc40 passes the header frame's animation): GetColumnAnimation 0x00579410
    int   SortTexture;    // +0x1C  AddColumn 0x0057a070's e: GetColumnAnimationSelected 0x00579470 returns it
    int   Unknown20;      // +0x20  still unknown by name: AddColumn 0x0057a070's f; GetColumnAnimationMouseOver 0x005794d0 returns it (its only reader)
};

#endif // SLISTWNDCOLUMN_H
