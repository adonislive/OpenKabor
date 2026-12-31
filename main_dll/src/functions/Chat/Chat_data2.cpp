// COMPILE_FLAGS: /O2
// Chat: variables with values.
#include "Chat.h"

int g_0x10057fc4 = 1;                   // 0x10057fc4: no code uses it
short shownReplyName = -1;              // 0x10057fc8 (our name): the place in replyNames of the name that Tab shows next, -1: the last one again
bool scrollToCurrentRoom = true;        // 0x10057fca (our name): the list of rooms has to show the room we are in
