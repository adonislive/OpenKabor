#include "EQ_Note.h"
#include <string.h>
// 0x004ce443 EQ_Note_EQ_Note
extern "C" char g_0x0062ffe0;
// 0x004ce443
EQ_Note::EQ_Note()
{
    strcpy(File, &g_0x0062ffe0);  // 0x005c63c0
}
