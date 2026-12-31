#include <string.h>
#include "Fonts.h"

// 0x10033bf0 -- returns a font for the values that Windows' CreateFont takes
HFONT FontManager::getFont(int height, int width, int escapement, int orientation, int weight, int italic,
                           int underline, int strikeOut, int charSet, int outPrecision,
                           int clipPrecision, int quality, int pitchAndFamily, const char *faceName)
{
    LOGFONTA settings;

    settings.lfHeight = height;
    settings.lfWidth = width;
    settings.lfEscapement = escapement;
    settings.lfOrientation = orientation;
    settings.lfWeight = weight;
    settings.lfItalic = italic;
    settings.lfUnderline = underline;
    settings.lfStrikeOut = strikeOut;
    settings.lfCharSet = charSet;
    settings.lfOutPrecision = outPrecision;
    settings.lfClipPrecision = clipPrecision;
    settings.lfQuality = quality;
    settings.lfPitchAndFamily = pitchAndFamily;
    strcpy(settings.lfFaceName, faceName);
    return getFontFor(&settings);
}
