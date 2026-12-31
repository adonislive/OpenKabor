#include "EQPlayer.h"
#include "CButtonWnd.h"

// 0x0040f068 CCharacterSelect_Init
// MMOBUGS's list's name only (EQClasses.h:1110, void Init(void)), by elimination: it is the one no-parameter void name
// in the list left without a function of ours. Ours: AlternateBackgroundAvailable, which describes only the last
// lines. It resets the screen state (Rotate and its button, SelectIndex = -1, Explore, BackButtonActive,
// EnterWorldRequested, LocationByClass, NewCharacterRequested), then sets g_pSelf->ZoneId to 0xb9 or 0xb8 by whether
// load2.s3d exists. Callers: the constructor 0x0040ee62 and Activate 0x0040f0d9.
#include "CCharacterSelect.h"
#include "EQMisc.h"   // DoesFileExist 0x004f2aa1
extern "C" char string_Load2S3d[];   // 0x005fc554
void CCharacterSelect::Init()   // 0x0040f068
{
    Rotate = 1;
    if (RotateButton) {
        ((CButtonWnd*)RotateButton)->SetCheck(1); // 0x00595790
    }
    SelectIndex = -1;
    Explore = 0;
    BackButtonActive = 0;
    EnterWorldRequested = 0;
    LocationByClass = 0;
    NewCharacterRequested = 0;
    if (g_pSelf) {
        if (DoesFileExist(string_Load2S3d) == 1) {   // 0x005fc554
            g_pSelf->ZoneId = 0xb9;
        } else {
            g_pSelf->ZoneId = 0xb8;
        }
    }
}
