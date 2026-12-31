// COMPILE_FLAGS: /O2
// Hardware: how many cycles one bsf takes, by the processor's family; the first three have none.
#include "Hardware.h"

unsigned int processor_cycles[12] = {   // 0x10059778 (Intel's name)
    0, 0, 0, 115, 47, 43, 38, 38, 38, 38, 38, 38
};
