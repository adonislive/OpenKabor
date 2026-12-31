// Fonts.h -- the font manager (0x10033970..0x10033eb3). FontManager is from the DLL's own text ("Could not create the font
// manager object."); the other names are ours.
#ifndef FONTS_H
#define FONTS_H

#include <windows.h>
#include "LinkedList.h"

class CachedFont {                      // 0x44 bytes: a font of Windows with what it was made from
public:
    CachedFont() throw();
    ~CachedFont();
    bool create(const LOGFONTA *settings);
    bool matches(const LOGFONTA *settings);
    LOGFONTA getSettings() { return settings; }

    HFONT font;                         // +0x00: 0 when Windows couldn't make it
    LOGFONTA settings;                  // +0x04
    short users;                        // +0x40: how often it was returned; nothing reads it
};

class FontManager {                     // 4 bytes: keeps every font it made, so that the same settings give the same font
public:
    FontManager();
    ~FontManager();
    HFONT getFont(int height, int width, int escapement, int orientation, int weight, int italic,
                                 int underline, int strikeOut, int charSet, int outPrecision,
                                 int clipPrecision, int quality, int pitchAndFamily, const char *faceName);
    HFONT getFontFor(const LOGFONTA *settings);
    int getFontSettings(HFONT font, LOGFONTA *settings);

    LinkedList *fonts;                  // +0x00: of CachedFont
};

extern FontManager *fontManagerInstance;   // 0x10295ab0: the only one; fontManager (0x1005e1b8) points to it too

FontManager * __cdecl fontmanager_get();
void __cdecl fontmanager_destroy();

// outside this module
void __cdecl logMessage(const char *format, ...);

#endif
