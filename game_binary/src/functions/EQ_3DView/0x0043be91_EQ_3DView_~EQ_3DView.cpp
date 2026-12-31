// COMPILE_FLAGS: /O1

#include "EQ_Overlay.h"

#include "EQ_3DView.h"

// 0x0043be91 EQ_3DView::~EQ_3DView
EQ_3DView::~EQ_3DView()
{
    DelButtons();
}
