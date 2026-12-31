#include "CDisplay.h"
extern "C" {
}

// 0x004aa8b7 CDisplay_ShowDisplay
// MMOBUGS's list (EQClasses.cpp:3511, after SetActorScaleFactor 0x004aa6ac and before Render_World 0x004aa8bc, as here),
// Mac (__ZN8CDisplay11ShowDisplayEv) and PPC (ShowDisplay__8CDisplayFv) name it. The code's name was ShowDisplayThunk,
// while ShowDisplay named DDrawUpdateDisplay 0x004ac9ed. It only calls DDrawUpdateDisplay.
// 0x004aa8b7
void CDisplay::ShowDisplay() { DDrawUpdateDisplay(); }   // 0x004aa8b7; 0x004ac9ed
