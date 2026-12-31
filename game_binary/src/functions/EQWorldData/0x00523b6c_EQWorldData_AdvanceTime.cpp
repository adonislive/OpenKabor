
// 0x00523b6c EQWorldData::AdvanceTime

#include <time.h>  // time (the real C runtime header)
#include "EQWorldData.h"
void EQWorldData::AdvanceTime(unsigned int nowMs)   // nowMs: EqGetTime's millisecond clock   // 0x00523b6c
{
    if (nowMs - LastUpdateTime >= 3000) {
        unsigned int rem = time(0) * 20 - BaseTime * 20;  // 0x005c664d

        unsigned int yearCount = rem / 0x1BAF800;
        rem -= yearCount * 0x1BAF800;

        unsigned int monthCount = rem / 0x24EA00;
        rem -= monthCount * 0x24EA00;

        unsigned int dayCount = rem / 0x15180;
        rem -= dayCount * 0x15180;

        unsigned int hourCount = rem / 0xE10;

        Minute = (char)((rem - hourCount * 0xE10) / 60) + BaseMinute;

        while (Minute > 59) {
            Minute -= 60;
            hourCount++;
        }

        Hour = BaseHour + (char)hourCount - 1;

        while (Hour > 23) {
            Hour += (char)0xE8;
            dayCount++;
        }

        Hour++;

        Day = BaseDay + (char)dayCount - 1;

        if (Day > 27) {
            do {
                monthCount++;
                Day += (char)0xE4;
            } while (Day > 27);
        }

        Day++;

        Month = BaseMonth + (char)monthCount;

        while (Month > 12) {
            Month += (char)0xF4;
            yearCount++;
        }

        short yr = BaseYear + (short)yearCount;
        Year = yr;

        if (yr > 9999) {
            Year = 0;
        }

        LastUpdateTime = nowMs;
    }
}
