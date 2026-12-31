#include "ItemList.h"

// 0x100315b0 -- the destructor: destroys the entries. Mistake of the DLL: their array isn't freed
// 0x10031590, the deleting destructor, is made by the compiler in this file
RegStrings::~RegStrings()
{
    if (count != 0 && entries != 0) {
        for (int i = 0; i < count; i++) {
            if (entries[i] != 0)
                delete entries[i];
        }
    }
}
