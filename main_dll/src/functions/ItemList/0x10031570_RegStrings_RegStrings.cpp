#include "ItemList.h"

// 0x10031570 -- the constructor: no entries yet; 0x100316b0 reads them
RegStrings::RegStrings()
{
    count = 0;
    entries = 0;
    index = 0;
}
