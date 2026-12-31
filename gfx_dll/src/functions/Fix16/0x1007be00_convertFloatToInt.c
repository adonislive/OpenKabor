/* 0x1007be00 convertFloatToInt (our name): convertFloatToInt(x, to) sets *to to x as a whole number, rounded the way the processor
   is set (a cast to int would cut the fraction off). All of it is assembly, see Fix16asm.h. */
#include "Fix16.h"
#include "Fix16asm.h"

FLOAT_TO_INT_FUNCTION(convertFloatToInt)
