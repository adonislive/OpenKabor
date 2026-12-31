#include "EQMisc.h"   // g_ErrorDialogInfo1, g_ErrorDialogInfo2
extern int g_0x0063b3a4; // best guess: null_00000000h_0063b3a4
extern int g_0x0063b3a8; // best guess: null_00000000h_0063b3a8

int __cdecl DialogFunc(int, int, short);   // 0x0049eba9 DialogFunc (CRaidWnd/), as its definer
// 0x0049eb7f showErrorDialog

typedef void* HINSTANCE;
typedef void* HWND;
typedef int (__stdcall *DLGPROC)(HWND, unsigned int, unsigned int, long);

extern "C" __declspec(dllimport) int __stdcall DialogBoxParamA(
    HINSTANCE, int, HWND, DLGPROC, long);


extern "C" int showErrorDialog(HINSTANCE hInst, HWND hWnd, int info1, int info2)   // 0x0049eb7f
{
    g_ErrorDialogInfo1 = info1;   // 0x0063b3a8
    g_ErrorDialogInfo2 = info2;   // 0x0063b3a4
    return DialogBoxParamA(hInst, 0x6c, hWnd, (DLGPROC)DialogFunc, 0);   // 0x0049eba9 DialogFunc, by symbol; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
}
