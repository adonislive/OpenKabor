/* 0x1003ff30 writeEnvironmentFileHeader: writes the six bytes _t3dScanBinaryFormatOK looks at; 0, or -49858 when they can't be written. The name is
   ours. */
#include "worldcache.h"

extern const char _t3dWldFileBinarySignature[6];   /* 0x100c7410: 02 3d 50 00 46 01 */

int __cdecl writeEnvironmentFileHeader(EnvironmentWriter* writer)   /* 0x1003ff30 */
{
    if (fwrite(_t3dWldFileBinarySignature, 1, 6, writer->file) != 6)   /* 0x100c7410 */
        return -49858;
    return 0;
}
