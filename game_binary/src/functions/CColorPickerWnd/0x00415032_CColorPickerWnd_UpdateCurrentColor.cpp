#include "CColorPickerWnd.h"
#include "CButtonWnd.h"

// 0x00415032 CColorPickerWnd_UpdateCurrentColor
// MMOBUGS's list's name only (EQClasses.h:1220, void UpdateCurrentColor(void)); ours: UpdateColorPreviewFromRGB.
// Callers: SetCurrentcolor 0x00414f87 and WndNotification 0x00415241.
// thiscall, no stack args, RET
// Reads RedValue / GreenValue / BlueValue, packs them into ABGR format,
// stores the colour into the preview button's DecalTint (TCButton[15]).
// ============================================================

void CColorPickerWnd::UpdateCurrentColor()   // 0x00415032
{
    int color = RedValue;
    color |= 0xFFFFFF00;
    color <<= 8;
    color |= (GreenValue & 0xFF);
    color <<= 8;
    color |= (BlueValue & 0xFF);
    TCButton[15]->DecalTint = color;
}
