// 0x00414cad CStmlWnd::GetSTMLText
// The text at +0x0FC by value -- CXStr.h's inline copy ctor is the interlocked increment
// (0x00414cad; before that int* g_0x00414cad(int** out) returning out)
#include "CStmlWnd.h"
// 0x00414cad
CXStr CStmlWnd::GetSTMLText() const {
    return Text;
}
