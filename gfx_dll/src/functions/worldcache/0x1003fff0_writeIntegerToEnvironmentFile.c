/* 0x1003fff0 writeIntegerToEnvironmentFile: writes a whole number in one, two or four bytes, after the token 8, 9 or 10. Always 0,
   also when the file could not take it. The name is ours. */
#include "worldcache.h"

int __cdecl writeIntegerToEnvironmentFile(EnvironmentWriter* writer, int value)   /* 0x1003fff0 */
{
    int data;
    int size = value == (char)value ? 1 : value == (short)value ? 2 : 4;

    switch (size) {
    case 1:
        writeToken(writer, 8);
        break;
    case 2:
        writeToken(writer, 9);
        break;
    case 3:
        size = 4;
    default:
        writeToken(writer, 10);
        break;
    }
    data = value;
    fwrite(&data, 1, size, writer->file);
    return 0;
}
