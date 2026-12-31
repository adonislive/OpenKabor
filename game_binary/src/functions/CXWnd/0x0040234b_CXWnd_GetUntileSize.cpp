
#include "CXWnd.h"
#include "CXSize.h"
// 0x0040234b
CXSize CXWnd::GetUntileSize()   // CXWnd vtable 0x005eaa94 slot 56, by value (0x0040234b)
{
    int width = Location.right - Location.left;
    int height = Location.bottom - Location.top;
    return CXSize(width, height);   // built in the hidden result (CXSize has a ctor)
}
