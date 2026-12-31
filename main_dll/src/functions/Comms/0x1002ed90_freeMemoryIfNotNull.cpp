#include <stdlib.h>
#include "Comms.h"

// 0x1002ed90 -- frees memory that malloc gave, unless the pointer is 0
void __cdecl freeMemoryIfNotNull(void *memory)
{
    if (memory != 0)
        free(memory);
}
