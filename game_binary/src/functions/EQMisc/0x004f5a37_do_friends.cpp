#include <stdlib.h>  // _itoa (the real C runtime header)
#include <string.h>  // strlen, strcpy, _stricmp (the real C runtime header)
#include "CFriendsWnd.h"

extern "C" int g_0x00806154;
extern "C" unsigned char g_0x008092d8;


#include "StringTable.h"

#include "CEverQuest.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8


void __cdecl do_friends(EQPlayer* unused, char* friendName)   // 0x004f5a37
{
    char buffer[0x100];
    int friendCount = 0;
    int emptySlot = -1;

    if (*friendName == 0) {
        char* hdr = g_pStringTable->getString(STR_LIST_OF_FRIENDS, 0); // 0x007f9490; 0x00550efe
        g_pEverQuest->dsp_chat(hdr); // 0x005380fd
        g_pEverQuest->dsp_chat((char*)("-----------------")); // 0x005380fd; 0x0060c93c

        char* p = g_FriendsList[0];
        do {
            if (*p != 0) {
                friendCount++;
                g_pEverQuest->dsp_chat(p); // 0x005380fd
            }
            p += 0x40;
        } while ((int)p < (int)g_FriendsList[30]);

        if (friendCount == 0) {
            char* m1 = g_pStringTable->getString(STR_YOU_HAVE_NO_FRIENDS_AWWW_HOW, 0); // 0x007f9490; 0x00550efe
            g_pEverQuest->dsp_chat(m1); // 0x005380fd
            char* m2 = g_pStringTable->getString(STR_MAYBE_YOU_SHOULD_ADD_ONE_BY, 0); // 0x007f9490; 0x00550efe
            g_pEverQuest->dsp_chat(m2); // 0x005380fd
        } else {
            build_token_string_PARAM((char*)(buffer), (int)(STR_YOU_HAVE_FRIEND_S), (char*)(_itoa(friendCount, (char*)(&g_0x00806154), 10)), 0, 0, 0, 0, 0, 0, 0, 0);  // 0x005d65ab
            g_pEverQuest->dsp_chat(buffer); // 0x005380fd
        }
    } else {
        if ((unsigned)strlen(friendName) > 0xf) {  // 0x005c69d0
            g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_THAT_IS_TOO_LONG_TO_BE, 0), 0xd, 1);   // 0x007f9490; 0x00550efe ; 0x00537f99
            return;
        }

        int currentIndex = 0;
        char* current = g_FriendsList[0];
        while ((int)current < (int)g_FriendsList[30]) {
            if (*current == 0) {
                emptySlot = currentIndex;
            } else if (_stricmp(current, friendName) == 0) {  // 0x005ca3d0
                goto do_remove;
            }
            current += 0x40;
            currentIndex++;
        }

        if (emptySlot == -1) goto do_listfull;

        strcpy(g_FriendsList[emptySlot], friendName);  // 0x005c63c0
        build_token_string_PARAM((char*)(buffer), (int)(STR_IS_NOW_YOUR_FRIEND), friendName, 0, 0, 0, 0, 0, 0, 0, 0);
        g_pEverQuest->dsp_chat(buffer); // 0x005380fd
        goto LAB_finalize;

    do_listfull:
        build_token_string_PARAM((char*)(buffer), (int)(STR_YOU_MAY_ONLY_HAVE_FRIENDS_IN), (char*)(_itoa(0x1e, (char*)(&g_0x00806154), 10)), 0, 0, 0, 0, 0, 0, 0, 0);  // 0x005d65ab
        g_pEverQuest->dsp_chat(buffer); // 0x005380fd
        return;

    do_remove:
        build_token_string_PARAM((char*)(buffer), (int)(STR_IS_NO_LONGER_YOUR_FRIEND), friendName, 0, 0, 0, 0, 0, 0, 0, 0);
        g_pEverQuest->dsp_chat(buffer); // 0x005380fd
        g_FriendsList[currentIndex][0] = 0;

    LAB_finalize:
        g_pEverQuest->ProcessLocalPCIni(0); // 0x0053dd81
    }

    if (g_bNewUI != 0 && g_pFriendsWnd != 0) {
        g_pFriendsWnd->UpdateFriendsList(); // 0x0041c56b
    }
}
