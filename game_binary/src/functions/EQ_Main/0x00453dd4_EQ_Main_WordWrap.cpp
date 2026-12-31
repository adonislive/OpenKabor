// 0x00453dd4 EQ_Main_WordWrap
// Mac (__ZN7EQ_Main8WordWrapEPcPKciiPi) and PPC (WordWrap__7EQ_MainFPcPCciiPi) name it; ours: CopyTextSegment. It
// copies into destBuffer the next part of the text that fits the width (0x00470e08), cut back to a space, and moves
// *currentPosition past it; it returns whether text is left. Caller: cacheAltAdvance 0x00453976 (three calls).
extern "C" __declspec(dllimport) int __stdcall lstrlenA(const char*);          // 0x005e316c lstrlenA
extern "C" __declspec(dllimport) char* __stdcall lstrcpyA(char*, const char*); // 0x005e3170 lstrcpyA

#include "EQ_Main.h"
#pragma optimize("y", off)
char EQ_Main::WordWrap(char* destBuffer, char* sourceText, int yPosition, int lineHeight, int* currentPosition)   // 0x00453dd4
{
    if (destBuffer && sourceText && currentPosition && *sourceText) {
        int (__stdcall *pLen)(const char*) = lstrlenA; // 0x005e316c
        int sourceLength = pLen(sourceText);
        if (*currentPosition <= sourceLength) {
            int length = pLen(sourceText);
            char* textSegment = truncateTextToWidth(sourceText + *currentPosition, yPosition, lineHeight);
            if (*textSegment) {
                int len = pLen(textSegment);
                if (*currentPosition + len >= length) {
                    lstrcpyA(destBuffer, textSegment); // 0x005e3170
                } else {
                    char lastChar = textSegment[len - 1];
                    int saved = len;
                    while (lastChar != ' ' && len > 0) {
                        textSegment[len - 1] = 0;
                        len--;
                        lastChar = textSegment[len - 1];
                    }
                    if (len == 0) {
                        textSegment = truncateTextToWidth(sourceText + *currentPosition, yPosition, lineHeight);
                        len = saved;
                    }
                    lstrcpyA(destBuffer, textSegment); // 0x005e3170
                    *currentPosition += len;
                    char ret = *currentPosition <= length;
                    return ret;
                }
            }
        }
    }
    return 0;
}
#pragma optimize("", on)
