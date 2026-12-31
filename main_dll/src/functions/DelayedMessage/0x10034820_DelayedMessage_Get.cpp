#include "DelayedMessage.h"

// 0x10034820 DelayedMessage::Get (the Mac client's name) -- the text, or an empty one
const wchar_t *DelayedMessage::Get()
{
    if (filled)
        return text;
    return L"\0";
}
