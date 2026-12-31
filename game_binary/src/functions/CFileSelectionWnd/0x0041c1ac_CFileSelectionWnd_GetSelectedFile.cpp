// 0x0041c1ac CFileSelectionWnd_GetSelectedFile
// MMOBUGS's list's name only (EQClasses.h:1896, CXStr GetSelectedFile(int)); ours: getFileSelectionWindowReference. It returns
// Name, the chosen file; the int is unused. Caller: CMusicPlayerWnd::WndNotification 0x0042898d (two calls).
// the by-value CXStr result through CXStr.h's inline copy ctor
// (was int* (int** dest, int unused), returning dest)
#include "Interlocked.h"

#pragma optimize("y", off)

#include "CFileSelectionWnd.h"
CXStr CFileSelectionWnd::GetSelectedFile(int unused)   // 0x0041c1ac
{
    return Name;
}
