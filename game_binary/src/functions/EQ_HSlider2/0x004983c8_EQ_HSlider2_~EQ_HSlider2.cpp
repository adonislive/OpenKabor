// COMPILE_FLAGS: /O1

#include "EQ_HSlider2.h"

// 0x004983c8 EQ_HSlider2::~EQ_HSlider2
EQ_HSlider2::~EQ_HSlider2()
{
    Active = 0;
    DelButtons();
}
