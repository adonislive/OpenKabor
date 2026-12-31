#include <sys/types.h>  // for <sys/stat.h>
#include <sys/stat.h>  // _stat (the real C runtime header)
#include <stdio.h>  // sprintf (the real C runtime header)
#include <string.h>  // strcpy (the real C runtime header)
// E2 = D1 + duplicated-call form in the save branch (crib: 0x00548348 saveCustom, same callee)
extern "C" {

    void __cdecl LoadStringFromCustomIniFile(char*, char*, char*, char*, int);   // 0x00437592

}
void __cdecl SaveToCustomIniFile(char* section, char* key, char* value);   // definer's C++ declaration; 0x0043751e
char* __cdecl GetCustomIniFilename();   // definer's C++ declaration; 0x00437498

#include "CEverQuest.h"
#include "EQMisc.h"   // g_FriendsList
void CEverQuest::ProcessLocalPCIni(int isLoadMode)   // 0x0053dd81
{
    char* currentEntry;
    char keyNameBuffer[128];
    int guildData[9];
    char valueBuffer[256];

    char* iniFilename = GetCustomIniFilename();   // 0x00437498
    int result = _stat(iniFilename, (struct _stat *)((int)guildData));  // 0x005c99a7

    if (result) {
        // Left on purpose (measured): with no ini file yet, rows 0 .. 19 of each list are copied from the list eqOptions1.opt
        // holds (g_OptionsFriendsList / g_OptionsIgnoreList, EQMisc.h) at their constant distance from the row the walk is on (all four
        // lists lie in _EverQuestinfo), and the friends walk ends at g_IgnoreList, the address the next walk starts from (the friends
        // list ends there). By name (g_OptionsFriendsList[row], or the walk ending at g_FriendsList[30]) the code differs.
        char* p = g_FriendsList[0];
        do {
            if ((int)p >= (int)g_FriendsList[20]) { *p = 0; }
            else { strcpy(p, p - 0x36188); }  // 0x005c63c0; g_OptionsFriendsList's row (see above)
            p += 0x40;
        } while ((int)p < (int)g_IgnoreList[0]);   // the end of g_FriendsList (see above)
        p = g_IgnoreList[0];
        do {
            if ((int)p >= (int)g_IgnoreList[20]) { *p = 0; }
            else { strcpy(p, p - 0x36e08); }  // 0x005c63c0; g_OptionsIgnoreList's row (see above)
            p += 0x40;
        } while ((int)p < (int)g_IgnoreList[30]);
        isLoadMode = 0;
    }

    char* ignoreList  = g_IgnoreList[0];
    char* section;
    char* dflt = "*NULL*";   // 0x005fbec0

    if (isLoadMode != 0) {
        isLoadMode = 0;
        currentEntry = g_FriendsList[0];
        section = "Friends";   // 0x00613290
        do {
            sprintf(keyNameBuffer, "Friend%d", isLoadMode);  // 0x005c5f6c; 0x00613284
            LoadStringFromCustomIniFile(section, keyNameBuffer, dflt, valueBuffer, 0x20);   // 0x00437592
            if (valueBuffer[0] == '*') { *currentEntry = 0; }
            else { strcpy(currentEntry, valueBuffer); }  // 0x005c63c0
            currentEntry += 0x40;
            isLoadMode += 1;
        } while ((int)currentEntry < (int)ignoreList);   // the end of g_FriendsList, the start of g_IgnoreList held in ignoreList, left on purpose (measured): ended as g_FriendsList[30] (this walk or the save walk below) the function is 22 bytes shorter and its frame 4 bytes smaller
        isLoadMode = 0;
        section = "Ignored";   // 0x0061327c
        char* q2 = ignoreList;
        do {
            sprintf(keyNameBuffer, "Ignored%d", isLoadMode);  // 0x005c5f6c; 0x00613270
            LoadStringFromCustomIniFile(section, keyNameBuffer, dflt, valueBuffer, 0x20);   // 0x00437592
            if (valueBuffer[0] == '*') { *q2 = 0; }
            else { strcpy(q2, valueBuffer); }  // 0x005c63c0
            isLoadMode++;
            q2 += 0x40;
        } while ((int)q2 < (int)g_IgnoreList[30]);
    } else {
        isLoadMode = 0;
        char* friendsList = g_FriendsList[0];
        section = "Friends";   // 0x00613290
        do {
            sprintf(keyNameBuffer, "Friend%d", isLoadMode);  // 0x005c5f6c; 0x00613284
            if (*friendsList == 0)
                SaveToCustomIniFile(section, keyNameBuffer, "*NULL*");   // 0x0043751e; 0x005fbec0
            else
                SaveToCustomIniFile(section, keyNameBuffer, friendsList);   // 0x0043751e
            isLoadMode++;
            friendsList += 0x40;
        } while ((int)friendsList < (int)ignoreList);   // the end of g_FriendsList, held in ignoreList, left on purpose: see the label at the load walk above (measured)
        char* ie2 = ignoreList;
        int counter = 0;
        section = "Ignored";   // 0x0061327c
        do {
            sprintf(keyNameBuffer, "Ignored%d", counter);  // 0x005c5f6c; 0x00613270
            if (*ie2 == 0)
                SaveToCustomIniFile(section, keyNameBuffer, "*NULL*");   // 0x0043751e; 0x005fbec0
            else
                SaveToCustomIniFile(section, keyNameBuffer, ie2);   // 0x0043751e
            ie2 += 0x40;
            counter++;
        } while ((int)ie2 < (int)g_IgnoreList[30]);
    }
}
