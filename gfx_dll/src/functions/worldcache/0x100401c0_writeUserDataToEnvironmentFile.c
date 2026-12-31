/* 0x100401c0 writeUserDataToEnvironmentFile: writes an actor's user data after the token 0x18, 0x98 from 256 bytes on. Always 0,
   also when the file could not take it. The name is ours. */
#include "worldcache.h"

int __cdecl writeUserDataToEnvironmentFile(EnvironmentWriter* writer, const char* data, int count)   /* 0x100401c0 */
{
    writeToken(writer, count < 256 ? 0x18 : 0x98);
    writeCharacters(writer, data, count);
    return 0;
}
