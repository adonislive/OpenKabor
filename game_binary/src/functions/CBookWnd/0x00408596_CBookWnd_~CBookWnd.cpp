#include "CBookWnd.h"

// 0x00408596 CBookWnd_~CBookWnd (full dtor)
typedef char CBookWnd_base_size_check[sizeof(CSidlScreenWnd) == 0x134 ? 1 : -1];
// 0x00408596
CBookWnd::~CBookWnd()   // 0x00408596 (0x0056e680)
{
    CleanPages(); // 0x0040885a
}
