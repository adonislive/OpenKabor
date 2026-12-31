
// 0x00550818 AudioPlayer::AudioPlayer (MMOBUGS Mp3Manager::Entry::Entry): it copies the path, and the name, or else the file
// name without its folder and extension
#include <string.h>  // strrchr (the real C runtime header)
extern "C" char* __cdecl Util_AllocateString(const char*);  // 0x0049ce1d; strdup

#include "AudioPlayer.h"
// 0x00550818
AudioPlayer::AudioPlayer(char* path, char* name, int seconds, int orderNumber)   // 0x00550818 the ctor
{
    FullPath = Util_AllocateString(path);   // 0x0049ce1d
    if (name && *name) {
        Name = Util_AllocateString(name);   // 0x0049ce1d
    } else {
        char* slash = strrchr(FullPath, '\\');  // 0x005c7090
        char* src;
        if (slash) {
            src = slash + 1;
        } else {
            src = FullPath;
        }
        char* alloc = Util_AllocateString(src);   // 0x0049ce1d
        Name = alloc;
        char* dot = strrchr(alloc, '.');  // 0x005c7090
        if (dot) {
            *dot = 0;
        }
    }
    RandomKey = 0;
    Duration = seconds;
    OrderNumber = orderNumber;
}
