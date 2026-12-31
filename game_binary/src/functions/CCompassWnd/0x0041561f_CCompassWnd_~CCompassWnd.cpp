#include "CSidlScreenWnd.h"
#include "CCompassWnd.h"

// 0x0041561f CCompassWnd_~CCompassWnd
// MOV [ECX], 0x5e46f8; JMP CSidlScreenWnd_~CSidlScreenWnd
// Thiscall dtor: set vtable, jump to parent dtor
CCompassWnd::~CCompassWnd()   // 0x0041561f
{
}
