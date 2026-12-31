/* 0x100400a0 writeFloatToEnvironmentFile: writes the token 12 and a number after it. Always 0, also when the file could not
   take them. The name is ours. */
#include "worldcache.h"

int __cdecl writeFloatToEnvironmentFile(EnvironmentWriter* writer, float value)   /* 0x100400a0 */
{
    writeToken(writer, 12);
    fwrite(&value, 1, 4, writer->file);
    return 0;
}
