extern char g_0x00809988;
// 0x00570bf0 DefaultWindowDrawTemplate_AtexitDestructor: the atexit callback (0x00570be0 registers it) that destroys
// g_DefaultWindowDrawTemplate (0x00809990) once, while its guard bit (g_0x00809988 & 1) is clear
#pragma optimize("t", on)


#include "CXWndDrawTemplate.h"   // its dtor out of line, 0x00570c10, g_DefaultWindowDrawTemplate
void DefaultWindowDrawTemplate_AtexitDestructor()   // 0x00570bf0
{
    if ((g_0x00809988 & 1) == 0) {
        g_0x00809988 |= 1;
        g_DefaultWindowDrawTemplate.CXWndDrawTemplate::~CXWndDrawTemplate();
    }
}
