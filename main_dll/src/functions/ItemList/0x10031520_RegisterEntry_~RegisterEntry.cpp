#include <stdlib.h>
#include "ItemList.h"

// 0x10031520 -- the destructor: frees the texts. Mistake of the DLL: the array of the choices isn't freed
// 0x10031430, the deleting destructor, is made by the compiler in this file
RegisterEntry::~RegisterEntry()
{
    if (size != 0 && items != 0) {
        for (int i = 0; i < size; i++) {
            if (items[i] != 0)
                free(items[i]);
        }
    }
    if (name != 0)
        free(name);
}
