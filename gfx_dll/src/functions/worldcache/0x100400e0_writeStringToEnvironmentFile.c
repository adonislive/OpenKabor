/* 0x100400e0 writeStringToEnvironmentFile (our name; writeEncryptedDataToBuffer here before): writes a string after the token 4.
   Always 0, also when the file could not take it. */
#include "worldcache.h"

int __cdecl writeStringToEnvironmentFile(EnvironmentWriter* writer, const char* text, int count)   /* 0x100400e0 */
{
    writeToken(writer, 4);
    writeCharacters(writer, text, count);
    return 0;
}
