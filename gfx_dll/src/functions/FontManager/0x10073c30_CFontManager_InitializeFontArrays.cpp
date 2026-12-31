/* 0x10073c30 CFontManager::InitializeFontArrays: which of the 28 entries serves each of the 7 styles in each of the 8 languages, and the
   entries' fonts: 0 to 6 are Arial, 7 to 13 (language 3) Japanese, 14 to 20 (language 1) Korean, where style 3 has 16 as style 2 does
   and 17 is not used, 21 to 27 (language 6) Chinese; the other languages use 0 to 6. The names of these three fonts go only into the
   entry's own name, not into its LOGFONT, so Windows chooses the font by the character set. Entry 6 gets no name. It sets language 0. */
// COMPILE_FLAGS: /O2
#include <string.h>
#include "FontManager.h"

void CFontManager::InitializeFontArrays()
{
    int i, j;

    logFontNumbers.SetCount(8);
    for (i = 0; i < 8; i++) {
        logFontNumbers[i].SetCount(7);
        for (j = 0; j < 7; j++)
            logFontNumbers[i][j] = (EAvailableLogFonts)j;
    }
    i = 3;
    logFontNumbers[i][0] = (EAvailableLogFonts)7;
    logFontNumbers[i][1] = (EAvailableLogFonts)8;
    logFontNumbers[i][2] = (EAvailableLogFonts)9;
    logFontNumbers[i][3] = (EAvailableLogFonts)10;
    logFontNumbers[i][4] = (EAvailableLogFonts)11;
    logFontNumbers[i][5] = (EAvailableLogFonts)12;
    logFontNumbers[i][6] = (EAvailableLogFonts)13;
    i = 1;
    logFontNumbers[i][0] = (EAvailableLogFonts)14;
    logFontNumbers[i][1] = (EAvailableLogFonts)15;
    logFontNumbers[i][2] = (EAvailableLogFonts)16;
    logFontNumbers[i][3] = (EAvailableLogFonts)16;
    logFontNumbers[i][4] = (EAvailableLogFonts)18;
    logFontNumbers[i][5] = (EAvailableLogFonts)19;
    logFontNumbers[i][6] = (EAvailableLogFonts)20;
    i = 6;
    logFontNumbers[i][0] = (EAvailableLogFonts)21;
    logFontNumbers[i][1] = (EAvailableLogFonts)22;
    logFontNumbers[i][2] = (EAvailableLogFonts)23;
    logFontNumbers[i][3] = (EAvailableLogFonts)24;
    logFontNumbers[i][4] = (EAvailableLogFonts)25;
    logFontNumbers[i][5] = (EAvailableLogFonts)26;
    logFontNumbers[i][6] = (EAvailableLogFonts)27;
    logFonts.SetCount(28);
    for (i = 0; i < 28; i++) {
        memset(&logFonts[i], 0, sizeof(LOGFONTA));
        logFonts[i].fontNode = NULL;
    }
    logFonts[0].lfHeight = 10;
    logFonts[0].lfWeight = 100;
    strcpy(logFonts[0].lfFaceName, "Arial");
    logFonts[1].lfHeight = 12;
    logFonts[1].lfWeight = 100;
    strcpy(logFonts[1].lfFaceName, "Arial");
    logFonts[2].lfHeight = 14;
    logFonts[2].lfWeight = 100;
    strcpy(logFonts[2].lfFaceName, "Arial");
    logFonts[3].lfHeight = 15;
    logFonts[3].lfWeight = 100;
    strcpy(logFonts[3].lfFaceName, "Arial");
    logFonts[4].lfHeight = 16;
    logFonts[4].lfWeight = 100;
    strcpy(logFonts[4].lfFaceName, "Arial");
    logFonts[5].lfHeight = 20;
    logFonts[5].lfWeight = 700;
    strcpy(logFonts[5].lfFaceName, "Arial");
    logFonts[6].lfHeight = 24;
    logFonts[6].lfWeight = 700;
    strcpy(logFonts[6].lfFaceName, "Arial");
    for (i = 0; i < 6; i++)
        logFonts[i].name.PrintString("%s%d", logFonts[i].lfFaceName, logFonts[i].lfHeight);
    logFonts[7].lfHeight = 12;
    logFonts[7].lfCharSet = SHIFTJIS_CHARSET;
    logFonts[7].maxTextures = 3;
    logFonts[7].textureSize = 256;
    logFonts[7].name = "MS PGothic";
    logFonts[8].lfHeight = 13;
    logFonts[8].lfCharSet = SHIFTJIS_CHARSET;
    logFonts[8].maxTextures = 3;
    logFonts[8].textureSize = 256;
    logFonts[8].name = "MS PGothic";
    logFonts[9].lfHeight = 14;
    logFonts[9].lfCharSet = SHIFTJIS_CHARSET;
    logFonts[9].maxTextures = 3;
    logFonts[9].textureSize = 256;
    logFonts[9].name = "MS PGothic";
    logFonts[10].lfHeight = 15;
    logFonts[10].lfCharSet = SHIFTJIS_CHARSET;
    logFonts[10].maxTextures = 3;
    logFonts[10].textureSize = 256;
    logFonts[10].name = "MS PGothic";
    logFonts[11].lfHeight = 16;
    logFonts[11].lfCharSet = SHIFTJIS_CHARSET;
    logFonts[11].maxTextures = 3;
    logFonts[11].textureSize = 256;
    logFonts[11].name = "MS PGothic";
    logFonts[12].lfHeight = 17;
    logFonts[12].lfCharSet = SHIFTJIS_CHARSET;
    logFonts[12].maxTextures = 3;
    logFonts[12].textureSize = 256;
    logFonts[12].name = "MS PGothic";
    logFonts[13].lfHeight = 18;
    logFonts[13].lfCharSet = SHIFTJIS_CHARSET;
    logFonts[13].maxTextures = 3;
    logFonts[13].textureSize = 256;
    logFonts[13].name = "MS PGothic";
    logFonts[14].lfHeight = 10;
    logFonts[14].lfCharSet = HANGUL_CHARSET;
    logFonts[14].maxTextures = 3;
    logFonts[14].textureSize = 256;
    logFonts[14].name = "Gulim";
    logFonts[15].lfHeight = 11;
    logFonts[15].lfCharSet = HANGUL_CHARSET;
    logFonts[15].maxTextures = 3;
    logFonts[15].textureSize = 256;
    logFonts[15].name = "Gulim";
    logFonts[16].lfHeight = 12;
    logFonts[16].lfCharSet = HANGUL_CHARSET;
    logFonts[16].maxTextures = 3;
    logFonts[16].textureSize = 256;
    logFonts[16].name = "Gulim";
    logFonts[17].lfHeight = 13;
    logFonts[17].lfCharSet = HANGUL_CHARSET;
    logFonts[17].maxTextures = 3;
    logFonts[17].textureSize = 256;
    logFonts[17].name = "Gulim";
    logFonts[18].lfHeight = 14;
    logFonts[18].lfCharSet = HANGUL_CHARSET;
    logFonts[18].maxTextures = 3;
    logFonts[18].textureSize = 256;
    logFonts[18].name = "Gulim";
    logFonts[19].lfHeight = 16;
    logFonts[19].lfCharSet = HANGUL_CHARSET;
    logFonts[19].maxTextures = 3;
    logFonts[19].textureSize = 256;
    logFonts[19].name = "Gulim";
    logFonts[20].lfHeight = 24;
    logFonts[20].lfCharSet = HANGUL_CHARSET;
    logFonts[20].maxTextures = 3;
    logFonts[20].textureSize = 256;
    logFonts[20].name = "Gulim";
    logFonts[21].lfHeight = 10;
    logFonts[21].lfCharSet = GB2312_CHARSET;
    logFonts[21].maxTextures = 3;
    logFonts[21].textureSize = 256;
    logFonts[21].name = "SimSun";
    logFonts[22].lfHeight = 12;
    logFonts[22].lfCharSet = GB2312_CHARSET;
    logFonts[22].maxTextures = 3;
    logFonts[22].textureSize = 256;
    logFonts[22].name = "SimSun";
    logFonts[23].lfHeight = 14;
    logFonts[23].lfCharSet = GB2312_CHARSET;
    logFonts[23].maxTextures = 3;
    logFonts[23].textureSize = 256;
    logFonts[23].name = "SimSun";
    logFonts[24].lfHeight = 15;
    logFonts[24].lfCharSet = GB2312_CHARSET;
    logFonts[24].maxTextures = 3;
    logFonts[24].textureSize = 256;
    logFonts[24].name = "SimSun";
    logFonts[25].lfHeight = 16;
    logFonts[25].lfCharSet = GB2312_CHARSET;
    logFonts[25].maxTextures = 3;
    logFonts[25].textureSize = 256;
    logFonts[25].name = "SimSun";
    logFonts[26].lfHeight = 20;
    logFonts[26].lfCharSet = GB2312_CHARSET;
    logFonts[26].maxTextures = 3;
    logFonts[26].textureSize = 256;
    logFonts[26].name = "SimSun";
    logFonts[27].lfHeight = 24;
    logFonts[27].lfCharSet = GB2312_CHARSET;
    logFonts[27].maxTextures = 3;
    logFonts[27].textureSize = 256;
    logFonts[27].name = "SimSun";
    language = SupportedLanguage_0;
}
