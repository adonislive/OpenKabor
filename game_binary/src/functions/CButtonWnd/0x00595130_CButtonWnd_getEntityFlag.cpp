#include "CButtonWnd.h"
#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)

// 0x00595130 CButtonWnd::getEntityFlag (ours; no source names it): returns IsEnabled; Draw 0x00594b00 picks a checked button's text
// colour with it
char CButtonWnd::getEntityFlag() { return IsEnabled; }   // 0x00595130
