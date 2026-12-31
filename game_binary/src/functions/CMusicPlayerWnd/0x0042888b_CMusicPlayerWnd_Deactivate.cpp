#include "CFileSelectionWnd.h"   // g_pFileSelectionWnd
#include "CMusicPlayerWnd.h"
// 0x0042888b CMusicPlayerWnd_Deactivate


#include "CXWnd.h"



void CMusicPlayerWnd::Deactivate()   // 0x0042888b
{
    unsigned char* pFlag = &FileDialogOpen;
    if (*pFlag != 0) {
        CXWnd* fswnd = g_pFileSelectionWnd;   // 0x0063d698; the file selection window
        if (fswnd != 0) {
            fswnd->Deactivate();
        }
        *pFlag = 0;
    }
    Activated = 0;
    ((CXWnd*)(this))->Show(0, 1); // 0x00572310
}
