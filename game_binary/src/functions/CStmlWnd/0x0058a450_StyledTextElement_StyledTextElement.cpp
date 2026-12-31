#include "CXStr.h"
// 0x0058a450 the constructor of a text line's 0x28-byte element (no source names its class), on the stand-in
// StyledTextElement_2d0::StyledTextElement_2d0: its string (+0x14) empty; the new[] of AssureExact 0x0058a2d0 and Assure 0x0058a840
// pass it to the vector constructor iterator. The element: five ints, the CXStr at +0x14, four ints (its destructor 0x00584200)
#pragma optimize("t", on)

struct StyledTextElement_2d0 {
    int f00, f04, f08, f0c, f10;
    CXStr str;
    int f18, f1c, f20, f24;
    StyledTextElement_2d0();
};

StyledTextElement_2d0::StyledTextElement_2d0()
{
    this->str.rep = 0;
}

#pragma optimize("", on)
