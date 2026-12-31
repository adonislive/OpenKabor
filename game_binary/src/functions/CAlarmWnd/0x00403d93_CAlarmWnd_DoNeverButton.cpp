#include "CButtonWnd.h"
#include "CAlarmWnd.h"

// 0x00403d93 CAlarmWnd_DoNeverButton
// MMOBUGS's name (EQClasses.h, CAlarmWnd's private DoNeverButton); ours: SaveAlarmWindowVisibilitySetting. It writes
// ShowAlarmWindow to eqclient.ini: "true" while NeverShowAgainCheckbox exists and is unchecked, else "false".

extern "C" __declspec(dllimport) int __stdcall WritePrivateProfileStringA(const char*, const char*, const char*, const char*);
extern "C" char g_0x005fb6b4;
extern "C" char strings_False;   // 0x005fb6e8


void CAlarmWnd::DoNeverButton()   // 0x00403d93
{
    const char* value;
    do {
        if ((int)NeverShowAgainCheckbox) {
            if (!NeverShowAgainCheckbox->Checked) {
                value = "true";   // 0x005fb6d0
                break;
            }
        }
        value = &strings_False;   // 0x005fb6e8
    } while (0);
    WritePrivateProfileStringA(&g_0x005fb6b4, "ShowAlarmWindow", value, ".\\eqclient.ini");   // 0x005fb6c0; 0x005fb6d8
}
