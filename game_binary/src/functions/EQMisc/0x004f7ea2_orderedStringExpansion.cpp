#include <stdio.h>  // sprintf (the real C runtime header)
#include <string.h>  // strcpy, strlen, memset (the real C runtime header)
#include <stdlib.h>  // atoi (the real C runtime header)
#include <ctype.h>  // isdigit (the real C runtime header)
extern "C" int g_0x00799770; // g_LocaleIndex (EQMisc.h's macro, which this file uses; EQMisc.h doesn't declare it); C, decided for this address
// 0x004f7ea2 orderedStringExpansion

extern "C" char g_0x0062ffe0[];



#include "StringTable.h"

#pragma optimize("y", off)

#include "GrammarRulesClass.h"
#include "EQMisc.h"   // g_LocaleIndex
extern "C" GrammarRulesClass g_GrammarRules;   // 0x007f9c58; the global instance (GrammarRulesClass.h)
extern "C" unsigned int* orderedStringExpansion(char* outputBuffer, const char* templateStringArg, char** parameterArrayArg, int skipParameterIndex, int recursionDepth)   // 0x004f7ea2
{
    char* templateString;
    char* outputPos;
    unsigned int currentIndex;
    char** parameterArray;
    char* parameterString;
    unsigned int id;
    unsigned int* stringTableEntry;
    int ruleNumber;
    char* sourceString;
    char numberBuffer[8];
    unsigned int tempBuffer[774];
    unsigned int grammarBuffer[512];
    char nextChar;
    char guardChar;
    int paramIndex;

    outputPos = outputBuffer;
    templateString = (char*)templateStringArg;
    if (recursionDepth == 0) {
        g_ExpansionFailed = 0;
        outputPos = outputBuffer;
    }
    ++recursionDepth;
    if (recursionDepth > 10) {
        g_ExpansionFailed = 1;
        sprintf(outputPos, g_0x0062ffe0);  // 0x005c5f6c
        return (unsigned int*)outputPos;
    }
    while (*templateString != '\0') {
        if (*templateString != '%') {
            *outputPos = *templateString;
            templateString++;
            outputPos++;
            continue;
        }
        memset(tempBuffer, 0, 0xc18);  // 0x005c6810
        nextChar = templateString[1];
        guardChar = templateString[1];
        parameterArray = parameterArrayArg;
        templateString++;
        if (guardChar == 'T' && parameterArray != (char**)0x0) {
            templateString++;
            paramIndex = *templateString;
            paramIndex = paramIndex + -0x30;
            templateString++;
            if (paramIndex <= 0) goto LAB_PCT_T1;
            if (!((paramIndex < 10) && (parameterArray[paramIndex - 1] != (char*)0x0))) {
                *outputPos = '%';
                outputPos++;
                *outputPos = 'T';
                outputPos++;
                templateString--;
                continue;
            }
            parameterString = parameterArray[paramIndex - 1];
            if (*parameterString == '\0' || parameterString == (char*)0x0) {
                sourceString = g_0x0062ffe0;
            }
            else {
                id = atoi(parameterString);  // 0x005c67f6
                if (id == skipParameterIndex) {
                    g_ExpansionFailed = 1;
                    return (unsigned int*)outputBuffer;
                }
                stringTableEntry = (unsigned int*)g_pStringTable->getString(id, 0); // 0x007f9490; 0x00550efe
                if (stringTableEntry == (unsigned int*)0x0) {
                    sourceString = g_0x0062ffe0;
                }
                else {
                    orderedStringExpansion((char*)tempBuffer, (const char*)stringTableEntry, parameterArray, id, recursionDepth);   // 0x004f7ea2
                    if (g_ExpansionFailed != 0) {
                        sprintf(outputBuffer, g_0x0062ffe0);  // 0x005c5f6c
                        return (unsigned int*)outputBuffer;
                    }
                    sourceString = (char*)tempBuffer;
                }
            }
            if (0) {
LAB_PCT_T1:
                *outputPos = '%';
                outputPos++;
                *outputPos = 'T';
                outputPos++;
                templateString--;
                continue;
            }
        }
        else if (nextChar == 'R') {
            templateString++;
            currentIndex = 0;
            memset(numberBuffer, 0, 8);  // 0x005c6810
            id = isdigit((int)*templateString);  // 0x005c85a4
            if (id != 0) {
                while (true) {
                    id = isdigit((int)*templateString);  // 0x005c85a4
                    if ((id == 0) || (currentIndex >= 8)) break;
                    numberBuffer[currentIndex] = *templateString;
                    currentIndex = currentIndex + 1;
                    templateString++;
                }
                ruleNumber = atoi(numberBuffer);  // 0x005c67f6
                orderedStringExpansion((char*)tempBuffer, templateString, parameterArray, 0xffffffff, recursionDepth);   // 0x004f7ea2
                if (g_ExpansionFailed != 0) {
                    sprintf(outputBuffer, g_0x0062ffe0);  // 0x005c5f6c
                    return (unsigned int*)outputBuffer;
                }
                templateString = (char*)g_GrammarRules.Resolve(g_LocaleIndex, ruleNumber, (char*)(grammarBuffer), (char*)tempBuffer); // 0x007f9c58; 0x0054bf5c
                goto LAB_R_TAIL;
            }
            *outputPos = '%';
            outputPos++;
            *outputPos = 'R';
            outputPos++;
            continue;
        }
        else if (nextChar == '%') {
            strcpy(outputPos, "%");  // 0x005c63c0; 0x0060c978
            outputPos++;
            templateString++;
            continue;
        }
        else if (nextChar == '#') {
            templateString++;
            currentIndex = 0;
            memset(numberBuffer, 0, 8);  // 0x005c6810
            id = isdigit((int)*templateString);  // 0x005c85a4
            while (id != 0 && currentIndex < 8) {
                numberBuffer[currentIndex] = *templateString;
                currentIndex++;
                id = isdigit((int)templateString[1]);  // 0x005c85a4
                templateString++;
            }
            if (0 < strlen(numberBuffer)) {  // 0x005c69d0
                id = atoi(numberBuffer);  // 0x005c67f6
                if (id == skipParameterIndex) {
                    g_ExpansionFailed = 1;
                    return (unsigned int*)outputBuffer;
                }
                stringTableEntry = (unsigned int*)g_pStringTable->getString(id, 0); // 0x007f9490; 0x00550efe
                if (stringTableEntry == (unsigned int*)0x0) {
                    sourceString = g_0x0062ffe0;
                }
                else {
                    orderedStringExpansion((char*)tempBuffer, (const char*)stringTableEntry, parameterArray, id, recursionDepth);   // 0x004f7ea2
                    if (g_ExpansionFailed != 0) {
                        sprintf(outputBuffer, g_0x0062ffe0);  // 0x005c5f6c
                        return (unsigned int*)outputBuffer;
                    }
                    sourceString = (char*)tempBuffer;
                }
            }
            else {
                *outputPos = '%';
                outputPos++;
                *outputPos = '#';
                outputPos++;
                continue;
            }
        }
        else {
            if ((parameterArray == (char**)0x0) || (nextChar <= '/') || (':' <= nextChar)) {
                *outputPos = '%';
                outputPos++;
                continue;
            }
            id = (int)nextChar - 0x30;
            templateString++;
            if (!(((0 < (int)id) && ((int)id < 10)) && (parameterArray[(int)id - 1] != (char*)0x0))) {
                continue;
            }
            if (id == skipParameterIndex) {
                    g_ExpansionFailed = 1;
                    return (unsigned int*)outputBuffer;
                }
            stringTableEntry = (unsigned int*)parameterArray[(int)id - 1];
            if (stringTableEntry == (unsigned int*)0x0) {
                sourceString = g_0x0062ffe0;
            }
            else {
                orderedStringExpansion((char*)tempBuffer, (const char*)stringTableEntry, parameterArray, id, recursionDepth);   // 0x004f7ea2
                if (g_ExpansionFailed != 0) {
                    sprintf(outputBuffer, g_0x0062ffe0);  // 0x005c5f6c
                    return (unsigned int*)outputBuffer;
                }
                sourceString = (char*)tempBuffer;
            }
        }
        strcpy(outputPos, sourceString);  // 0x005c63c0
        outputPos = outputPos + strlen(sourceString);  // 0x005c69d0
        continue;
        if (0) {
 LAB_R_TAIL:
            sourceString = (char*)grammarBuffer;
            strcpy(outputPos, sourceString);  // 0x005c63c0
            outputPos = outputPos + strlen(sourceString);  // 0x005c69d0
            continue;
        }
    }
    if (outputPos != (char*)0x0) {
        *outputPos = '\0';
        return (unsigned int*)outputBuffer;
    }
    else {
        *outputPos = '\0';
        return (unsigned int*)outputBuffer;
    }
}
