#include <time.h>  // time (the real C runtime header)
#include <stdio.h>  // sscanf (the real C runtime header)
#include "EQMisc.h"   // g_AlarmHours, g_AlarmMinutes, g_AlarmTime
extern int g_0x00807df4; // iAlarmHoursSet
extern int g_0x00807e00; // iAlarmMinutesSet
extern int g_0x008090a4; // iAlarmTime
#include "CSidlScreenWnd.h"
#include "CEditWnd.h"
#include "CAlarmWnd.h"

// 0x00403dc9 CAlarmWnd::WndNotification
// __thiscall, RET 12 (3 stack params), EBP frame, SEH (__EH_prolog 0x5d8400)
// this=EDI, zero cache=EBX, format=ESI
// Two CXStr destructors at -0x1c (hours) and -0x18 (minutes)


extern "C" char g_0x0080640c;   // bAlarmSet

#include "CXStr.h"
#include "CXWnd.h"

#define VF virtual void
#undef VF


// 0x00403dc9 (the real virtual, so the vtable slot reaches it)
int CAlarmWnd::WndNotification(CXWnd* sender, unsigned int msg, void* data)   // 0x00403dc9
{
    CAlarmWnd* const self = this;
    if (msg == 1) {
        if ((int)sender == (int)(self)->OkButton) {
            int hours = 0, minutes = 0;
            if (self->HoursEditbox) {
                ::sscanf(self->HoursEditbox->GetWindowTextA().operator char*(),  // 0x005c6729; 0x00577e80
                                (const char*)"%d", &hours);   // 0x005fb348
                if (hours < 0) hours = 0;
            }
            if (self->MinutesEditbox) {
                ::sscanf(self->MinutesEditbox->GetWindowTextA().operator char*(),  // 0x005c6729; 0x00577e80
                                (const char*)"%d", &minutes);   // 0x005fb348
                if (minutes < 0) minutes = 0;
                if (minutes >= 0x3c) {
                    int extra = (unsigned int)minutes / 0x3c;
                    hours += extra;
                    minutes += extra * -0x3c;
                }
            }
            g_AlarmHours = hours;   // 0x00807df4
            g_AlarmMinutes = minutes;   // 0x00807e00
            g_AlarmTime = ::time(0);  // 0x008090a4; 0x005c664d
            g_0x0080640c = 1;
            g_AlarmTime += (hours * 0x3c + minutes) * 0x3c;   // 0x008090a4
            DoNeverButton(); // 0x00403d93
            Show(0, 1); // 0x00572310
        } else if ((int)sender == (int)(self)->CancelButton) {
            DoNeverButton(); // 0x00403d93
            Show(0, 1); // 0x00572310
        }
    }
    return CSidlScreenWnd::WndNotification(sender, msg, data); // 0x0056e920
}
