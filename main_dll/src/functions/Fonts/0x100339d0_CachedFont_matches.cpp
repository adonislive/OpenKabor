#include <string.h>
#include "Fonts.h"

// 0x100339d0 -- returns whether this is the font for these settings
bool CachedFont::matches(const LOGFONTA *settings)
{
    return this->settings.lfHeight == settings->lfHeight
        && this->settings.lfWidth == settings->lfWidth
        && this->settings.lfEscapement == settings->lfEscapement
        && this->settings.lfOrientation == settings->lfOrientation
        && this->settings.lfWeight == settings->lfWeight
        && this->settings.lfItalic == settings->lfItalic
        && this->settings.lfUnderline == settings->lfUnderline
        && this->settings.lfStrikeOut == settings->lfStrikeOut
        && this->settings.lfCharSet == settings->lfCharSet
        && this->settings.lfOutPrecision == settings->lfOutPrecision
        && this->settings.lfClipPrecision == settings->lfClipPrecision
        && this->settings.lfQuality == settings->lfQuality
        && this->settings.lfPitchAndFamily == settings->lfPitchAndFamily
        && strcmp(this->settings.lfFaceName, settings->lfFaceName) == 0;
}
