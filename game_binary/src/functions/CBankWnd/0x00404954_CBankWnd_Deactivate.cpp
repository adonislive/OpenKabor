// 0x00404954 CBankWnd::Deactivate() no-arg thunk -> Deactivate(true)

#pragma optimize("y", off)
#include "CBankWnd.h"
void CBankWnd::Deactivate()   // 0x00404954
{
    Deactivate(true); // 0x00404877
}
#pragma optimize("y", on)
