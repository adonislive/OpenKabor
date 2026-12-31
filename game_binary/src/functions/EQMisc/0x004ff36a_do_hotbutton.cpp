
// 0x004ff36a /hotbutton
// __cdecl(EQPlayer* unused, char* commandString) -> void
// The *(char* volatile*)&sourceString read in the second strcpy below forces the EDI flip (sourceString
//       spills, hotButtonIndex takes EDI), as the binary has it.

#include <string.h>  // strcpy (the real C runtime header)
#include <stdlib.h>  // atoi (the real C runtime header)
#include "StringTable.h"

#include "CEverQuest.h"

int __cdecl AutoCreateSocialAndHotbutton(char* buttonName, char* buttonCommand, unsigned int buttonIndex, int slotId);   // definer's C++ declaration; 0x004ff251
extern "C" int   __cdecl UTF8_isdigit(char* str, int* count);    // 0x00556124; UTF8_isdigit

class EQPlayer;   // Mac / PPC parameter type of do_hotbutton
// 0x004ff36a
void do_hotbutton(EQPlayer* unused, char* commandString)
{
    char hotButtonCommand[256];
    char firstWord[64];
    char secondWord[64];
    int hotButtonIndex = 0;
    int result;
    char* sourceString;
    int charCount;
    char* digitParser;

    sourceString = (char*)g_pEverQuest->GrabFirstWord2(commandString, firstWord, 0x40); // 0x00545b0f
    commandString = (char*)g_pEverQuest->GrabFirstWord2(sourceString, secondWord, 0x40); // 0x00545b0f

    if (firstWord[0] == '\0') {
        g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_HOTBUTTON_NAME_COLOR_TEXT, 0)); // 0x007f9490; 0x00550efe ; 0x005380fd
        g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_NAME_A_HOTBUTTON_WILL_AUTOMATICALLY_BE, 0)); // 0x007f9490; 0x00550efe ; 0x005380fd
        g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_COLOR_OPTIONAL_USES_THIS_COLOR_NUMBER, 0)); // 0x007f9490; 0x00550efe ; 0x005380fd
        g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_TEXT_UP_TO_60_CHARACTER_MACRO, 0)); // 0x007f9490; 0x00550efe ; 0x005380fd
    } else {
        result = 0;
        while (secondWord[result] != '\0') {
            if (UTF8_isdigit(&secondWord[result], &charCount) == 0)   // 0x00556124
                goto LAB_notdigit;
            result += charCount;
        }
        strcpy(hotButtonCommand, commandString);  // 0x005c63c0
        hotButtonIndex = atoi(secondWord);  // 0x005c67f6
        if (0) {
LAB_notdigit:
            strcpy(hotButtonCommand, *(char* volatile*)&sourceString);  // 0x005c63c0
        }
LAB_register:
        if (AutoCreateSocialAndHotbutton(firstWord, hotButtonCommand, hotButtonIndex, -1) >= 0)   // 0x004ff251
            g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_SUCCESSFULLY_CREATED_HOTBUTTON, 0)); // 0x007f9490; 0x00550efe ; 0x005380fd
        else
            g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_ERROR_COULD_NOT_CREATE_HOTBUTTON_TYPE, 0)); // 0x007f9490; 0x00550efe ; 0x005380fd
    }
}
