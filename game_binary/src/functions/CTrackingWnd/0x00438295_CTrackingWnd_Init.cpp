#include "CTrackingWnd.h"

// 0x00438295 CTrackingWnd_Init
// MMOBUGS's list's name only (EQClasses.h:4602, void Init(void); EQClasses.cpp:2816, between the constructor
// 0x00437f45 and Activate 0x004382a1, as this address sits in ours); Mac and PPC have no such name. Ours: RefreshTracking.
// It zeroes UpdateTime and refreshes the controls. One caller: Activate 0x004382a1, the way other windows call their Init.
void CTrackingWnd::Init() {   // 0x00438295
    UpdateTime = 0;
    UpdateTrackingControls(); // 0x0043851b
}
