#include "Chat.h"

// replyNameCount is defined here, with a starting value: the compiler then knows its alignment and reads it as a whole int (0x1001ae30).
// lastReplyName and the pragmas stand here for the link: the two variables share the 4-byte word at 0x100633d4, and with both pragmas on one
// section VC6 keeps the order of the lines, even with "= 0".
#pragma bss_seg(".datz$100633d4")
#pragma data_seg(".datz$100633d4")
short replyNameCount = 0;               // 0x100633d4 (our name): number of names in replyNames
short lastReplyName = 0;                // 0x100633d6 (our name): the place of the last name in replyNames
#pragma data_seg()
#pragma bss_seg()

// 0x1001adb0 -- remembers who sent a private message, unless it is the same as the last; of ten names the oldest goes. Mistake of the DLL: a server's
// name of 0x14 characters or more runs over its place in replyNames
void __cdecl addReplyName(const wchar_t *name)
{
    int i;

    if (wcscmp(replyNames[lastReplyName], name) != 0) {   // 0x10061ac8, 0x100633d6
        if (replyNameCount < 10) {   // 0x100633d4
            wcscpy(replyNames[replyNameCount++], name);   // 0x10061ac8, 0x100633d4
        } else {
            for (i = 1; i < 10; i++)
                wcscpy(replyNames[i - 1], replyNames[i]);   // 0x10061ac8
            wcscpy(replyNames[9], name);   // 0x10061ac8
        }
        lastReplyName = replyNameCount - 1;   // 0x100633d6, 0x100633d4
        shownReplyName = lastReplyName;   // 0x10057fc8, 0x100633d6
    }
}
