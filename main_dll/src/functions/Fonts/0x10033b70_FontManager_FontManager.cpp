#include "Fonts.h"

// 0x10033b70 -- the constructor: starts with an empty list of fonts
FontManager::FontManager()
{
    fonts = new LinkedList;
    if (fonts != 0)
        initializeLinkedList(fonts);
}
