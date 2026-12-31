#include "CComboWnd.h"

// 0x005a1620 CComboWnd::getWidthFromObject: the window's width (Location.right - Location.left); our name, no source has it
#pragma optimize("t", on)
int CComboWnd::getWidthFromObject()   // 0x005a1620
{ return Location.right - Location.left; }
#pragma optimize("", on)
