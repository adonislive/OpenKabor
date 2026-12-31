#include "CDisplay.h"
#include "EQGfx_Dx8.h"   // t3dUpdateDisplay

// 0x004ac9ed CDisplay_DDrawUpdateDisplay
// MMOBUGS names it at the address (eqgame.h:611, CDisplay__DDrawUpdateDisplay; its list EQClasses.cpp:3559); Mac
// (__ZN8CDisplay18DDrawUpdateDisplayEv) and PPC too. Ours was ShowDisplay. Its whole body updates the display (below).

// 0x004ac9ed
void CDisplay::DDrawUpdateDisplay() { t3dUpdateDisplay(RenderContext); }   // 0x007f9bc8
