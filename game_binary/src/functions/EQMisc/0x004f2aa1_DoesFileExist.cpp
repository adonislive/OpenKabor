
// 0x004f2aa1 DoesFileExist

#include <sys/types.h>  // for <sys/stat.h>
#include <sys/stat.h>  // _stat (the real C runtime header)
// 0x004f2aa1
unsigned char DoesFileExist(const char* filename)   // 0x004f2aa1 (was extern C g_0x004f2aa1, now the Mac / PPC name, C++ linkage)
{
    char buf[0x24];
    unsigned char result = (_stat(filename, (struct _stat *)(buf)) == 0);  // 0x005c99a7
    return result;
}
