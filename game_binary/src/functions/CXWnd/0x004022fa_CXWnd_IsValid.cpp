// 0x004022fa member byte getter
#include "CXWnd.h"
// 0x004022fa
bool CXWnd::IsValid() { return *(bool*)&ValidCXWnd; }   // ValidCXWnd's byte returned as the bool unchanged on purpose (measured: `return ValidCXWnd;` normalises it to 0/1 and changes the code)   // CXWnd vtable 0x005eaa94 slot 0 (0x004022fa)
