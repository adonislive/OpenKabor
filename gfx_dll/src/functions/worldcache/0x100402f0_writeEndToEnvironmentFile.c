/* 0x100402f0 writeEndToEnvironmentFile (our name; closeEnvironmentFile here before; token 3 ends the input for _t3dScanBinaryGetToken
   0x10036470): writes the token 3; 0, or -49858 when it can't be written. */
#include "worldcache.h"

int __cdecl writeEndToEnvironmentFile(EnvironmentWriter* writer)   /* 0x100402f0 */
{
    return writeToken(writer, 3);
}
