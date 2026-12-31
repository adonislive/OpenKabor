#include "UI.h"
#include "Language.h"

// 0x100053e0 -- puts the fonts for the client's language into use
void __cdecl setFontsByLanguage()
{
    if (getConfigFileReader(true, "eqfecfg.cfg")->language == LANGUAGE_JAPANESE) {
        largeFont = largeFontJapanese;   // 0x1005e1c8, 0x1005e1f0
        boldFont = boldFontJapanese;   // 0x1005e1cc, 0x1005e1f4
        normalFont = normalFontJapanese;   // 0x1005e1c0, 0x1005e1e8
        smallFont = smallFontJapanese;   // 0x1005e1c4, 0x1005e1ec
        smallBoldFont = smallBoldFontJapanese;   // 0x1005e1d0, 0x1005e1f8
    }
    else if (getConfigFileReader(true, "eqfecfg.cfg")->language == LANGUAGE_KOREAN) {
        largeFont = largeFontKorean;   // 0x1005e1c8, 0x1005e204
        boldFont = boldFontKorean;   // 0x1005e1cc, 0x1005e208
        normalFont = normalFontKorean;   // 0x1005e1c0, 0x1005e1fc
        smallFont = smallFontKorean;   // 0x1005e1c4, 0x1005e200
        smallBoldFont = smallBoldFontKorean;   // 0x1005e1d0, 0x1005e20c
    }
    else {
        largeFont = largeFontWestern;   // 0x1005e1c8, 0x1005e1dc
        boldFont = boldFontWestern;   // 0x1005e1cc, 0x1005e1e0
        normalFont = normalFontWestern;   // 0x1005e1c0, 0x1005e1d4
        smallFont = smallFontWestern;   // 0x1005e1c4, 0x1005e1d8
        smallBoldFont = smallBoldFontWestern;   // 0x1005e1d0, 0x1005e1e4
    }
}
