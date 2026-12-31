#include "EQMisc.h"   // g_ErrorDialogInfo1, g_ErrorDialogInfo2
extern int g_0x0063b3a4; // g_ErrorDialogInfo2 (EQMisc.h)
extern int g_0x0063b3a8; // g_ErrorDialogInfo1 (EQMisc.h)
// 0x0049eba9 DialogFunc CRaidWnd / RaidWnd.cpp
// __cdecl, ret int.

extern "C" __declspec(dllimport) int __stdcall GetDlgItem(int, int);
extern "C" __declspec(dllimport) int __stdcall SetWindowTextA(int, const char*);
extern "C" __declspec(dllimport) int __stdcall EndDialog(int, int);


#include "StringTable.h"


int __cdecl DialogFunc(int dialog, int message, short controlId)   // 0x0049eba9
{
    if (message == 0x110) {
        if (g_ErrorDialogInfo1 == 0)   // 0x0063b3a8
            SetWindowTextA(GetDlgItem(dialog, 0x3ec), g_pStringTable->getString(STR_GENERAL_NOTIFICATION, 0)); // 0x007f9490; 0x00550efe
        else
            SetWindowTextA(GetDlgItem(dialog, 0x3ec), (char*)g_ErrorDialogInfo1);   // 0x0063b3a8
        if (g_ErrorDialogInfo2 == 0)   // 0x0063b3a4
            SetWindowTextA(GetDlgItem(dialog, 0x3eb), g_pStringTable->getString(STR_PLEASE_PRESS_OK, 0)); // 0x007f9490; 0x00550efe
        else
            SetWindowTextA(GetDlgItem(dialog, 0x3eb), (char*)g_ErrorDialogInfo2);   // 0x0063b3a4
        return 1;
    }
    if (message == 0x111 && controlId == 1) {
        EndDialog(dialog, 1);
        return 1;
    }
    return 0;
}
