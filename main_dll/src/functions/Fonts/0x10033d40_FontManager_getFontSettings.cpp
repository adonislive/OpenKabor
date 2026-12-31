#include <string.h>
#include "Fonts.h"

// 0x10033d40 -- copies the settings of a font that this manager made. Returns 1 if it did make it, else 0. getSettings returns the whole record, and the
// DLL copies all of it again for each field. The only caller, 0x10007020, asks about fonts that UI made without this manager, so it gets 0
int FontManager::getFontSettings(HFONT font, LOGFONTA *settings)
{
    for (LinkedListNode *node = fonts->first; node != 0; node = node->next) {
        CachedFont *cached = (CachedFont *)node->data;
        if (cached != 0 && cached->font == font) {
            settings->lfHeight = cached->getSettings().lfHeight;
            settings->lfWidth = cached->getSettings().lfWidth;
            settings->lfEscapement = cached->getSettings().lfEscapement;
            settings->lfOrientation = cached->getSettings().lfOrientation;
            settings->lfWeight = cached->getSettings().lfWeight;
            settings->lfItalic = cached->getSettings().lfItalic;
            settings->lfUnderline = cached->getSettings().lfUnderline;
            settings->lfStrikeOut = cached->getSettings().lfStrikeOut;
            settings->lfCharSet = cached->getSettings().lfCharSet;
            settings->lfOutPrecision = cached->getSettings().lfOutPrecision;
            settings->lfClipPrecision = cached->getSettings().lfClipPrecision;
            settings->lfQuality = cached->getSettings().lfQuality;
            settings->lfPitchAndFamily = cached->getSettings().lfPitchAndFamily;
            strcpy(settings->lfFaceName, cached->getSettings().lfFaceName);
            return 1;
        }
    }
    return 0;
}
