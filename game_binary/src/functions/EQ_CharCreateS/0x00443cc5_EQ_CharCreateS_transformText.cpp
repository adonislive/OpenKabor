// 0x00443cc5 EQ_CharCreateS_transformText
// thiscall, this=ESI, RET 4, 1 stack param

#include <string.h>  // strcpy, strlen, strncpy (the real C runtime header)
extern "C" char g_0x0062ffe0[];                                    // EmptyString


#include "EQ_CharCreateS.h"
void EQ_CharCreateS::transformText(char* text)   // 0x00443cc5
{
    char buffer[1024];
    int i;
    int cutPos;
    int searchPos;
    int spaceFound;
    unsigned int sourceLength;

    Unknown668[0] = 0;
    SourceText[0] = 0;
    DescriptionText[0] = 0;
    int length = strlen(text);  // 0x005c69d0
    for (i = 0; i < length; i++) {
        if (text[i] == '@') {
            strncpy(SourceText, text, i);  // 0x005c6f90
            SourceText[i] = 0;
            strcpy(text, text + i + 1);  // 0x005c63c0
            break;
        }
    }
    strcpy(DescriptionText, text);  // 0x005c63c0
    cutPos = 0;
    RecordCount = 0;
    length = strlen(SourceText);  // 0x005c69d0
    if (length < 0x5a) {
        strcpy(&TextRecords[RecordCount * 0x6e], SourceText);  // 0x005c63c0
        RecordCount = RecordCount + 1;
    } else {
        sourceLength = strlen(SourceText);  // 0x005c69d0
        while (0x5a < sourceLength) {
            spaceFound = 0;
            searchPos = 0x5a;
            do {
                if (spaceFound == 0 && SourceText[searchPos] == ' ') {
                    spaceFound = 1;
                    cutPos = searchPos;
                }
                searchPos = searchPos - 1;
            } while (0x4e < searchPos);
            if (spaceFound == 0) {
                cutPos = 0x5a;
            }
            strcpy(buffer, g_0x0062ffe0);  // 0x005c63c0
            strncpy(buffer, SourceText, cutPos);  // 0x005c6f90
            buffer[cutPos] = 0;
            strcpy(SourceText, &SourceText[cutPos + 1]);  // 0x005c63c0
            strcpy(&TextRecords[RecordCount * 0x6e], buffer);  // 0x005c63c0
            RecordCount = RecordCount + 1;
            sourceLength = strlen(SourceText);  // 0x005c69d0
        }
        sourceLength = strlen(SourceText);  // 0x005c69d0
        if (0 < sourceLength) {
            strcpy(&TextRecords[RecordCount * 0x6e], SourceText);  // 0x005c63c0
            RecordCount = RecordCount + 1;
        }
    }
}
