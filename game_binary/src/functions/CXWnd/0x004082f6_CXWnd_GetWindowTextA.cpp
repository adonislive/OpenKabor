// 0x004082f6 CXWnd::GetWindowTextA -- PPC GetWindowTextA() const: a copy of the window text Text (+0x60)
// returned by value (the CXStr copy ctor adds a reference). Was the stand-in stub_gwta with a hand-written increment.
#include "CXWnd.h"

CXStr CXWnd::GetWindowTextA() const   // 0x004082f6
{
    return Text;
}
