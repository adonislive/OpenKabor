// DelayedMessage.h -- a large text with the time it came and the version text (0x10034750..0x1003482f).
// DelayedMessage is the DLL's own name (type record 0x10059c40, vtable 0x10051520); Insert and Get are the Mac client's
// names; the others are ours.
#ifndef DELAYEDMESSAGE_H
#define DELAYEDMESSAGE_H

#include <stddef.h>
#include <time.h>

class DelayedMessage {                  // 0x4000c bytes, vtable 0x10051520
public:
    DelayedMessage();
    virtual ~DelayedMessage();
    void Insert(const wchar_t *text, time_t stamp);
    const wchar_t *Get();

    bool filled;                        // +0x04
    time_t stamp;                       // +0x08
    wchar_t text[0x20000];              // +0x0c: Insert copies up to 0x20000 characters, but clears only 0x20000 bytes, half of the room
};

extern char versionText[];              // 0x102a5bdc: the version, which getVersionString returns

char *__cdecl getVersionString();

#endif
