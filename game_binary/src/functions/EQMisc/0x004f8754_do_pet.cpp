#include "EQPlayer.h"
#include <stdio.h>  // sprintf (the real C runtime header)
#include <string.h>  // strcpy (the real C runtime header)
extern int g_0x0060c998; // format string 1
// 0x004f8754 do_pet
// Mac __Z6do_petP8EQPlayerPc, PPC do_pet__FP8EQPlayerPc; the old label was EQ::/pet (no class EQ in our code).
// __cdecl(EQPlayer* unused, char* commandText)


extern "C" int UTF8_stricmp(char*, char*);          // 0x00555d15; UTF8_stricmp
extern "C" int UTF8_strlen(char*);                          // 0x00555ab6
extern "C" int UTF8_strnicmp(char*, char*, int);     // 0x00555db4; UTF8_strnicmp
extern "C" char* UTF8_characterAt(char*, int);          // 0x00555afb
extern "C" EQPlayer* GetClosestPlayerFromPartialName(char* name, EQPlayer* self);              // 0x005082a1



#include "StringTable.h"


#include "CEverQuest.h"


void __cdecl do_pet(EQPlayer* unused, char* commandText)   // 0x004f8754
{
    char searchNameBuffer[256];
    char targetNameBuffer[256];
    char* lookupString;
    int characterCount;
    int command;
    int targetId;
    unsigned int i;
    unsigned int* currentStringId;
    char* textPtr;
    EQPlayer* targetEntity;
    char* currentChar;
    unsigned char character;
    int zero = 0;

    command = 0;
    targetId = 0;
    if (UTF8_stricmp(commandText, g_pStringTable->getString(STR_BACK_OFF, 0)) != 0) { // 0x00555d15; 0x007f9490; 0x00550efe
        if (UTF8_stricmp(commandText, g_pStringTable->getString(STR_CALM_DOWN, 0)) != 0) { // 0x00555d15; 0x007f9490; 0x00550efe
            if (UTF8_stricmp(commandText, g_pStringTable->getString(STR_TAUNT_PET_COMMAND, 0)) == 0) { // 0x00555d15; 0x007f9490; 0x00550efe
                command = 0xb;
                goto issue;
            }
            if (UTF8_stricmp(commandText, g_pStringTable->getString(STR_TAUNT_OFF, 0)) != 0) { // 0x00555d15; 0x007f9490; 0x00550efe
                if (UTF8_stricmp(commandText, g_pStringTable->getString(STR_NOTAUNT, 0)) != 0) { // 0x00555d15; 0x007f9490; 0x00550efe
                    if (UTF8_stricmp(commandText, g_pStringTable->getString(STR_NO_TAUNT, 0)) != 0) { // 0x00555d15; 0x007f9490; 0x00550efe
                        if (UTF8_stricmp(commandText, g_pStringTable->getString(STR_TAUNT_ON, 0)) == 0) { // 0x00555d15; 0x007f9490; 0x00550efe
                            command = 0xd;
                        }
                        else if (UTF8_stricmp(commandText, g_pStringTable->getString(STR_GET_LOST, 0)) == 0) { // 0x00555d15; 0x007f9490; 0x00550efe
                            command = 0x2;
                        }
                        else if (UTF8_stricmp(commandText, g_pStringTable->getString(STR_AS_YOU_WERE, 0)) == 0) { // 0x00555d15; 0x007f9490; 0x00550efe
                            command = 0x3;
                        }
                        else if (UTF8_stricmp(commandText, g_pStringTable->getString(STR_GUARD_HERE, 0)) == 0) { // 0x00555d15; 0x007f9490; 0x00550efe
                            command = 0x5;
                        }
                        else if (UTF8_stricmp(commandText, g_pStringTable->getString(STR_GUARD_ME, 0)) == 0) { // 0x00555d15; 0x007f9490; 0x00550efe
                            command = 0x6;
                        }
                        else if (UTF8_stricmp(commandText, g_pStringTable->getString(STR_FOLLOW_ME, 0)) == 0) { // 0x00555d15; 0x007f9490; 0x00550efe
                            command = 0x8;
                        }
                        else {
                            if (UTF8_stricmp(commandText, g_pStringTable->getString(STR_SIT_DOWN, 0)) != 0) { // 0x00555d15; 0x007f9490; 0x00550efe
                                if (UTF8_stricmp(commandText, g_pStringTable->getString(STR_SIT, 0)) != 0) { // 0x00555d15; 0x007f9490; 0x00550efe
                                    if (UTF8_stricmp(commandText, g_pStringTable->getString(STR_STAND_UP, 0)) != 0) { // 0x00555d15; 0x007f9490; 0x00550efe
                                        if (UTF8_stricmp(commandText, g_pStringTable->getString(STR_STAND, 0)) != 0) { // 0x00555d15; 0x007f9490; 0x00550efe
                                            if (UTF8_stricmp(commandText, g_pStringTable->getString(STR_REPORT_HEALTH, 0)) != 0) { // 0x00555d15; 0x007f9490; 0x00550efe
                                                if (UTF8_stricmp(commandText, g_pStringTable->getString(STR_HEALTH_REPORT, 0)) != 0) { // 0x00555d15; 0x007f9490; 0x00550efe
                                                    if (UTF8_stricmp(commandText, g_pStringTable->getString(STR_HEALTH, 0)) != 0) { // 0x00555d15; 0x007f9490; 0x00550efe
                                                        if (UTF8_stricmp(commandText, g_pStringTable->getString(STR_HOLD, 0)) == 0) { // 0x00555d15; 0x007f9490; 0x00550efe
                                                            command = 0xc;
                                                        }
                                                        else {
                                                            if (UTF8_stricmp(commandText, g_pStringTable->getString(STR_TARGET, 0)) == 0) { // 0x00555d15; 0x007f9490; 0x00550efe
                                                                command = 0xf;
                                                            }
                                                            else {
                                                                if (UTF8_stricmp(commandText, g_pStringTable->getString(STR_WHO_LEADER, 0)) != 0) { // 0x00555d15; 0x007f9490; 0x00550efe
                                                                    if (UTF8_stricmp(commandText, g_pStringTable->getString(STR_LEADER, 0)) != 0) { // 0x00555d15; 0x007f9490; 0x00550efe
                                                                        if (UTF8_stricmp(commandText, g_pStringTable->getString(STR_FEIGN, 0)) == 0) { // 0x00555d15; 0x007f9490; 0x00550efe
                                                                            command = 0x11;
                                                                        }
                                                                        else {
                                                                            unsigned int attackCommandIds[10] = {
                                                                                0x3324, 0x3325, 0x3326, 0x3327, 0x3328,
                                                                                0x3329, 0x332a, 0x332b, 0x332c, 0x332d };
                                                                            i = 0;
                                                                            currentStringId = attackCommandIds;
                                                                            while (i < 0xa) {
                                                                                lookupString = g_pStringTable->getString(*currentStringId, (bool*)(zero)); // 0x007f9490; 0x00550efe
                                                                                characterCount = UTF8_strlen(lookupString);   // 0x00555ab6
                                                                                if (UTF8_strnicmp(commandText, lookupString, characterCount) == 0) {   // 0x00555db4
                                                                                    textPtr = UTF8_characterAt(commandText, characterCount);   // 0x00555afb
                                                                                    if (textPtr != 0 && (character = *textPtr) != 0)
                                                                                        goto joined;
                                                                                    goto no_arg;
                                                                                }
                                                                                i = i + 1;
                                                                                currentStringId = currentStringId + 1;
                                                                            }
                                                                        }
issue:
    g_pEverQuest->IssuePetCommand(command, targetId); // 0x00547749
    return;

no_arg:
    targetEntity = g_pTarget;
    if (targetEntity == 0) {
        goto issue;
    }
    if (targetEntity == g_pSelf) {
        goto issue;
    }
    command = 0x7;
    targetId = targetEntity->SpawnId;
    goto issue;

joined:
    while (character == 0x20) {
        textPtr = textPtr + 1;
        character = *textPtr;
    }
    strcpy(targetNameBuffer, textPtr);  // 0x005c63c0
    currentChar = targetNameBuffer;
    if (targetNameBuffer[0] != 0) {
        do {
            if (*currentChar == ' ') {
                *currentChar = '_';
            }
            currentChar = currentChar + 1;
        } while (*currentChar != 0);
    }
    targetEntity = GetClosestPlayerFromPartialName(targetNameBuffer, g_pSelf);   // 0x005082a1
    if (targetEntity == 0) {
        sprintf(searchNameBuffer, (char*)&g_0x0060c998, targetNameBuffer);  // 0x005c5f6c
        targetEntity = GetClosestPlayerFromPartialName(searchNameBuffer, g_pSelf);   // 0x005082a1
        if (targetEntity == 0) {
            sprintf(searchNameBuffer, "a_%s", targetNameBuffer);  // 0x005c5f6c; 0x0060c990
            targetEntity = GetClosestPlayerFromPartialName(searchNameBuffer, g_pSelf);   // 0x005082a1
            if (targetEntity == 0) {
                sprintf(searchNameBuffer, "#a_%s", targetNameBuffer);  // 0x005c5f6c; 0x0060c988
                targetEntity = GetClosestPlayerFromPartialName(searchNameBuffer, g_pSelf);   // 0x005082a1
                if (targetEntity == 0) {
                    goto issue;
                }
            }
        }
    }
set_spawn:
    command = 0x7;
    targetId = targetEntity->SpawnId;
    goto issue;

                                                                    }
                                                                }
                                                                command = 0x10;
                                                            }
                                                        }
                                                        goto issue;
                                                    }
                                                }
                                            }
                                                command = 0x4;
                                                goto issue;
                                        }
                                    }
                                        command = 0xa;
                                        goto issue;
                                }
                            }
                                command = 0x9;
                                goto issue;
                        }
                        goto issue;
                    }
                }
            }
            command = 0xe;
            goto issue;
        }
    }
    command = 0x1;
    goto issue;
}
