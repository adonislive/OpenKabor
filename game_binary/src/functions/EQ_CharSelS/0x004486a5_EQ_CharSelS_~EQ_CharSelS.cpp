// COMPILE_FLAGS: /O1

#include "EQ_Overlay.h"

#include "EQ_CharSelS.h"

// 0x004486a5 EQ_CharSelS::~EQ_CharSelS
EQ_CharSelS::~EQ_CharSelS()
{
    DelButtons();
}
