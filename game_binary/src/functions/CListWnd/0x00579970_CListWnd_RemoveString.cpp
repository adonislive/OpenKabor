// 0x00579970 CListWnd::RemoveString (MMOBUGS, Mac RemoveString(int)): removes the row -- the later lines move up one, their cells copied --
// clears the current row and column if it was the row, and recalculates the scroll range (CalculateVSBRange 0x0057b8f0)

#include "CListWnd.h"
#include "SListWndLine.h"   // the lines and cells (were the local views SListWndLine_RS / SListWndCell_RS and a local SListWndCell)
extern "C" {
}

#pragma optimize("t", on)

#include "CXStr.h"


// Left on purpose: the definer's declaration -- 0x0057d0f0 / 0x0057d610, a line's cell-array resize and copy (ArrayClass<SListWndCell>), are still defined on CListItemArray under those link names (name_va.txt; CListWnd/0x0057d0f0, 0x0057d610), so the call goes through it.
struct CListItemArray { void ResizeItemArray(int count); };   // a list line's cell array: the definer's declaration (?ResizeItemArray@CListItemArray@@QAEXH@Z, 0x0057d0f0)




// 0x00579970
void CListWnd::RemoveString(int row)
{
    if (row >= 0 && row < Lines.count) {
        if (CurSel == row) {
            CurSel = -1;
            CurCol = -1;
        }
        int n = *(volatile int*)&Lines.count;   // qualified on purpose (measured): the plain read and a separate pointer local both change the code
        if (row < n && Lines.data != 0) {
            int rowIndex = row;
            if (row < n - 1) {
                do {
                    SListWndLine* arr = Lines.data;
                    SListWndLine* src = &arr[rowIndex + 1];
                    SListWndLine* dst = &arr[rowIndex];

                    if (dst != src) {
                        SListWndCell* ptr = dst->Cells.data;
                        delete[] ptr;   // ??_M 0x005c64b0 + ~SListWndCell 0x00579950 + operator delete 0x005c63b3
                        dst->Cells.data = 0;
                        dst->Cells.alloc = 0;
                        dst->Cells.count = 0;
                        if (src->Cells.count != 0) {
                            ((CListItemArray*)&dst->Cells)->ResizeItemArray(src->Cells.count);   /* 0x0057d0f0: the line's cells at +0 */   // 0x0057d0f0
                            if (dst->Cells.data != 0) {
                                int column = 0;
                                if (src->Cells.count > 0) {
                                    do {
                                        SListWndCell* s = &arr[rowIndex + 1].Cells.data[column];
                                        SListWndCell* d = &arr[rowIndex].Cells.data[column];
                                        d->TextureAnimation = s->TextureAnimation;
                                        d->Text = s->Text; // 0x00576140
                                        d->Color = s->Color;
                                        column++;
                                    } while (column < src->Cells.count);
                                }
                            }
                            dst->Cells.count = src->Cells.count;
                        }
                    }

                    dst->Data = src->Data;
                    dst->Height = src->Height;
                    dst->Selected = src->Selected;
                    dst->Enabled = src->Enabled;
                    rowIndex++;
                } while (rowIndex < Lines.count - 1);
            }
            Lines.count--;
        }
        CalculateVSBRange();
    }
}

#pragma optimize("", on)
