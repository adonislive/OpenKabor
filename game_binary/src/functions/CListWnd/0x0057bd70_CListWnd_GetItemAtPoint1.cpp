// 0x0057bd70 CListWnd::GetItemAtPoint (MMOBUGS CListWnd__GetItemAtPoint1, Mac GetItemAtPoint(CXPoint, int*, int*) const): the row
// and column of the visible cell holding the point (both left as they were if none; GetItemRect 0x0057bb40); with no column
// pointer, the row only (0x0057bd00); with no row pointer, the column is -1

#include "CListWnd.h"
#include "CXPoint.h"


#pragma optimize("t", on)
// 0x0057bd70
void CListWnd::GetItemAtPoint(CXPoint pt, int* outRowIndex, int* outColumnIndex) const   // 0x0057bd70
{
    CXRect* itemRect;
    int rowIndex;
    int columnIndex;

    if (outRowIndex != 0) {
        if (outColumnIndex != 0) {
            rowIndex = FirstVisibleLine;
            if (rowIndex < Lines.count) {
                do {
                    columnIndex = 0;
                    if (0 < Columns.count) {
                        do {
                            itemRect = &this->GetItemRect(rowIndex, columnIndex);   // 0x0057bb40
                            if (pt.x >= itemRect->left && pt.x < itemRect->right &&
                                pt.y >= itemRect->top && pt.y < itemRect->bottom) {
                                *outRowIndex = rowIndex;
                                *outColumnIndex = columnIndex;
                                return;
                            }
                            columnIndex = columnIndex + 1;
                        } while (columnIndex < Columns.count);
                    }
                    rowIndex = rowIndex + 1;
                } while (rowIndex < Lines.count);
            }
        }
        else {
            *outRowIndex = GetItemAtPoint(pt);   // 0x0057bd00
            return;
        }
    }
    else {
        if (outColumnIndex != 0) {
            *outColumnIndex = -1;
        }
    }
    return;
}
