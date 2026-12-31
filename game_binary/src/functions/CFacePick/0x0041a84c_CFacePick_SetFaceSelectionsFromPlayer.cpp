#include "EQPlayer.h"
class EQPlayer;


// 0x0041a84c CFacePick::SetFaceSelectionsFromPlayer
#include "CFacePick.h"
void CFacePick::SetFaceSelectionsFromPlayer()   // 0x0041a84c
{
    if (g_pSelf) {
        BeardStyleSel = (char)g_pSelf->BeardStyle;
        BeardColorSel = (char)g_pSelf->BeardColor;
        HairStyleSel = (char)g_pSelf->HairStyle;
        HairColorSel = (char)g_pSelf->HairColor;
        EyeColor1Sel = (char)g_pSelf->EyeColor1;
        EyeColor2Sel = (char)g_pSelf->EyeColor2;
        FaceSel = (char)g_pSelf->Face;
        g_pSelf->GetBaseFaceNbr( // 0x005203e6
            (unsigned char)g_pSelf->Face, &BaseFace);
    }
}
