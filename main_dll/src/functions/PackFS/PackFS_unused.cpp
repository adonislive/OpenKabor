// COMPILE_FLAGS: /O2 /GR
/* Functions no code calls. The text "rb" (0x10057b00) stands in the DLL behind PackFS's "PFS " (0x10057af8) and before the type records of PackFS's
   classes (0x10057b08), but only functions far behind it use it (0x1002eda0, 0x1002f050, 0x100315f0). So a function of PackFS used it first.
   And the C library's exception template (throw.obj, 0x10052a38), which no code uses, stands behind msize.obj's table (0x10052a20), which comes with
   atexit (only __onexit calls _msize; the first file that asks for atexit is PackFS_data.cpp), and before timeset.obj's names of days (0x10052a58),
   which 0x10018720 brings with localtime. Without the dynamic_cast here the template is not in the DLL (tried). So a function between PackFS_data.cpp
   and 0x10018720 used dynamic_cast; eqgfx has a dropped dynamic_cast in PackFS too (its PackFS_unused3.cpp).
   The linker drops them, so the DLL has no code of them; what they did beyond this, and their names, are not known. */
#include <stdio.h>
#include "SharedString.h"

FILE *unused_0x10057b00(const char *name)
{
    return fopen(name, "rb");
}

SharedArray<char>::SharedT* unused_0x10052a38(ShareBase* object)
{
    return dynamic_cast<SharedArray<char>::SharedT*>(object);
}
