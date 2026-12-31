// COMPILE_FLAGS: /O1

#include "EQ_Overlay.h"

#include "EQ_Bag.h"

// 0x0043d605 EQ_Bag::~EQ_Bag
EQ_Bag::~EQ_Bag()
{
    DelButtons();
}
