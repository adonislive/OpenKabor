#include "EQ_Requestor2.h"
#include "StringTable.h"   // the constants this file now names
#include "EqSoundManager.h"
#include "CEverQuest.h"
#include <string.h>  // strcmp (the real C runtime header)
extern int g_0x0079831c; // best guess: ZoneUnavailable
extern int g_0x0079861c; // best guess: g_isZoneLoading
extern int g_0x007d01e0; // best guess: g_chatColorScheme
// 0x004494f6 EQ_CharSelS_ProcessButton - v18: delay zero-constant creation (if(field88), fieldA4=0 inside branches)

#include "EQMisc.h"   // EqGetTime 0x004f35e0




#pragma optimize("y", off)
#include "EQ_CharSelS.h"
void EQ_CharSelS::ProcessButton(short buttonGroup, short button)   // 0x004494f6
{
    ButtonGroup = buttonGroup;
    if (MouseDown) {
        IdleCount = 0;
        if (buttonGroup == 0)
            PressedButton = button;
    } else {
        IdleCount = 0;
        if (g_0x0079861c == 0) {
            g_pRequestor2->Deactivate();
            if (buttonGroup == 0) {
                if (button <= 7) {
                    g_0x0079831c = 0;
                    if (strcmp(g_pEverQuest->CharNames[button], "<none>") != 0) {  // 0x005c6940; 0x005fc560
                        SelectCharacter((int)button, 1); // 0x0044965f
                    } else {
                        CreateRequested = 1;
                    }
                } else {
                    switch (button) {
                    case 8:
                        break;
                    case 9:
                        {
                            short s80 = SelectedCharacter;
                            if (s80 < 0) return;
                            build_token_string_PARAM(g_pRequestor2->Text, (int)(STR_ARE_YOU_ABSOLUTELY_SURE_YOU_WANT_TO_DELETE_EQCHARSELS), g_pEverQuest->CharNames[s80], 0, 0, 0, 0, 0, 0, 0, 0);
                            g_pRequestor2->Unknown0B0 = 1;
                            g_pRequestor2->Activate();
                            g_pRequestor2->ExpireTime = EqGetTime() + 0x2710;
                        }
                        return;
                    case 10:
                        QuitRequested = 1;
                        return;
                    case 11:
                        if (g_0x007d01e0 == 0) return;
                        SelectedCharacter = 0x4e20;
                        break;
                    default:
                        return;
                    }
                    EnterWorldRequested = 1;
                    g_pEqSoundManager->SetMusicSelection(4, 0); // 0x004d54c1
                }
            }
        }
    }
}
#pragma optimize("", on)
