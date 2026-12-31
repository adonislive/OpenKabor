// COMPILE_FLAGS: /O1

#include "EQ_Overlay.h"

#include "EQ_CharCreateS.h"

// 0x00440b01 EQ_CharCreateS::~EQ_CharCreateS
EQ_CharCreateS::~EQ_CharCreateS()
{
    Active = 0;
    DelButtons();
}
