#include "EQ_Button.h"
struct tagRECT { long left; long top; long right; long bottom; };
typedef struct tagRECT RECT;

extern "C" __declspec(dllimport) int __stdcall CopyRect(RECT*, const RECT*);

// 0x0043fd33 EQ_Button_SetRect_EQ
// Mac (__ZN9EQ_Button10SetRect_EQEP7tagRECT) and PPC (SetRect_EQ__9EQ_ButtonFP7tagRECT) name it; ours:
// SetOverlayElementRect. It copies the rect into Rect. Callers: EQ_Overlay::add_overlay_element 0x0046a359,
// EQ_Overlay::AddButton 0x0046a401, EQ_Columns 0x004cbb8b (three calls).
void EQ_Button::SetRect_EQ(int* rectPtr)   // 0x0043fd33
{
    CopyRect((RECT*)Rect, ((RECT*)rectPtr));
}
