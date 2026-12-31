#include <string.h>  // strcpy, strlen, strcat (the real C runtime header)
#include "EQ_Character.h"   // the constants this file now names
extern char* g_0x0060e570[]; // name_tables (array of char*)
extern char g_0x0078c454[]; // CreateName_the_name (return buffer)
// 0x0050585c CreateName
// Mac __Z10CreateNamesh, PPC CreateName__FsUc; the old label was EQ::CreateName(short raceId, char gender) (no class EQ in
// our code).

extern "C" char  g_0x0062ffe0[];   // EmptyStringValue ""

#include "EQMisc.h"
extern "C" char  isVowel(char);                      // 0x00505a6c
char RandomVowel();   // definer's C++ declaration; 0x00505cd4
char NameFailsOnBasicChecks(char *nameString);   // definer's C++ declaration; 0x00505aa6
char __cdecl NameFailsOnTableChecks(char* name, short raceIndex);   // definer's C++ declaration; 0x00505c6a

extern "C" void* memcpy(void*, const void*, unsigned int);
#pragma intrinsic(memcpy)

char* CreateName(short raceId, unsigned char gender)   // 0x0050585c
{
    char* result = g_0x0078c454;
    char name[0x800];
    char* nameParts[5];
    int partLengths[5];
    int partProbabilities[5];
    char finalName[14];
    int totalLength;
    int attemptCount;

    strcpy(result, "YourNameHere");  // 0x005c63c0; 0x0060fc48
    if (raceId == RACE_IKSAR) raceId = 0xd;
    if (raceId == RACE_VAH_SHIR) raceId = 0xe;
    if (raceId < 0 || raceId > 0xe)
        return result;
    attemptCount = 0;
    {
        do {
            strcpy(name, g_0x0062ffe0);  // 0x005c63c0
            int namePartIndex = 0;
            totalLength = 0;
            do {
                nameParts[namePartIndex] = 0;
                if (namePartIndex == 0) partProbabilities[0] = 100;
                else if (namePartIndex == 1) partProbabilities[1] = 0x50;
                else if (namePartIndex == 3) partProbabilities[3] = 100;
                else if (namePartIndex == 4) partProbabilities[4] = gender ? 0x64 : 0;
                else partProbabilities[namePartIndex] = 0x50;
                int randomValue = RandNbr() % 0x65;
                if (partProbabilities[namePartIndex] == 100 ||
                    randomValue < partProbabilities[namePartIndex]) {
                    int idx = RandNbr() % 10;
                    char* namePart = g_0x0060e570[namePartIndex + (idx + raceId * 10) * 5];
                    nameParts[namePartIndex] = namePart;
                    int len = strlen(namePart);  // 0x005c69d0
                    totalLength += len;
                    partLengths[namePartIndex] = len;
                }
                char* p = nameParts[namePartIndex];
                if (p != 0) strcat(name, p);  // 0x005c63d0
                namePartIndex++;
            } while (namePartIndex < 5);
            attemptCount++;
            if (totalLength >= 4 && totalLength <= 0xf) {
                if (isVowel(name[0]) == 0 &&   // 0x00505a6c
                    isVowel(name[1]) == 0 &&   // 0x00505a6c
                    name[1] == name[2]) {
                    finalName[0] = name[0];
                    finalName[1] = RandomVowel();   // 0x00505cd4
                    int nameLength = 2;
                    int newLen = totalLength + 1;
                    if (nameLength < newLen) {
                        int copyLength = newLen - 2;
                        memcpy(finalName + 2, name + 1, copyLength);
                        nameLength = copyLength + 2;
                    }
                    finalName[nameLength] = 0;
                    strcpy(name, finalName);  // 0x005c63c0
                }
                if (NameFailsOnBasicChecks(name) == 0 && NameFailsOnTableChecks(name, raceId) == 0)   // 0x00505aa6; 0x00505c6a
                    break;
            }
        } while (attemptCount < 0x32);
        strncpy_terminated(result, name, 0xf);   // 0x004ef43b
    }
    return result;
}
