// COMPILE_FLAGS: /O2 /GR
/* Functions no code calls. The DLL has the name IsBadReadPtr (0x100cf030) between those the C library's open (0x100bb62a) and getcwd
   (0x100bb955) use: that is where dynamic_cast's code, of which nothing is left, stands; getcwd itself in front of setvbuf (0x100bba88), which
   outputTrace 0x10085650 brings; and the order of the import table (0x100c7000) comes out only with one more import of KERNEL32 from the C
   library, here the one of access. So functions between 0x10082d90 and 0x10085650 used them.
   The linker drops them, so the DLL has no code of them; what they did beyond this, and their names, are not known. */
#include <direct.h>
#include <io.h>
#include "SharedString.h"

SharedArray<char>::SharedT* unused_0x100cf030(ShareBase* object)
{
    return dynamic_cast<SharedArray<char>::SharedT*>(object);
}

char* unused_0x100bb955(char* path)
{
    return _getcwd(path, 260);   /* 260: _MAX_PATH */
}

int unused_0x100c7000b(const char* path)
{
    return _access(path, 0);   /* 0: only whether it is there */
}
