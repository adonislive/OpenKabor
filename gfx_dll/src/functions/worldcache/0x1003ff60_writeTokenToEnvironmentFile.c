/* 0x1003ff60 writeTokenToEnvironmentFile (our name; writeByteToEnvironmentFile here before): writes a token: one byte, or two from 128
   on; 0, or -49858 when it can't be written. */
#include "worldcache.h"

int __cdecl writeTokenToEnvironmentFile(EnvironmentWriter* writer, int token)   /* 0x1003ff60 */
{
    return writeToken(writer, token);
}
