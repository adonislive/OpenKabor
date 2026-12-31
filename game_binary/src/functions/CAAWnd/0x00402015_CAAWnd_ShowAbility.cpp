// 0x00402015 CAAWnd_ShowAbility
#include "CListWnd.h"


#pragma optimize("y", off)

#include "CAAWnd.h"
void CAAWnd::ShowAbility(int abilityId)   // 0x00402015
{
    int foundRow = -1;
    int foundCol = -1;
    BringToFront(1); // 0x00573a80
    int numRows = NumGroups;
    int rowIndex = 0;
    if (numRows > 0)
    {
        do {
            int colCount = ListCount[rowIndex];
            int col = 0;
            if (colCount > 0)
            {
                do {
                    if (Abilities[rowIndex][col][0] == abilityId)
                    {
                        foundRow = rowIndex;
                        foundCol = col;
                    }
                    col++;
                } while (col < colCount);
            }
            rowIndex++;
        } while (rowIndex < numRows);
        if (foundRow >= 0)
        {
            int page = SelectedTab;
            CListWnd* listWnd = Lists[page];
            if (listWnd)
            {
                listWnd->SetCurSel(foundCol);
            }
            SelectedTab = foundRow;
            SelectedRow = foundCol;
            UpdateSelected(); // 0x00401789
            Update();
        }
    }
}
#pragma optimize("", on)
