/* 0x10073a10 CFontManager::GetCachedFont: the font of a style in the language set, made when it is first asked for; NULL when that fails
   (CreateCachedFont 0x100738e0). It goes to the end of the list: the font at the front is the one used longest ago. */
// COMPILE_FLAGS: /O2
#include "FontManager.h"

CCachedFont* CFontManager::GetCachedFont(EFontStyles style) const
{
    EAvailableLogFonts number = logFontNumbers[language][style];
    SLogFontEntry& entry = logFonts[number];

    if (entry.fontNode == NULL)
        entry.fontNode = CreateCachedFont(number);
    else
        fonts.MoveToEnd(entry.fontNode);
    if (entry.fontNode != NULL)
        return entry.fontNode->font;
    return NULL;
}
