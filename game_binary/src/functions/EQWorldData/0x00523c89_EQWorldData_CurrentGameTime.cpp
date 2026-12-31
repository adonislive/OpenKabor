#include <stdio.h>  // sprintf (the real C runtime header)
#include <string.h>  // strcpy (the real C runtime header)

// 0x00523c89 EQWorldData::CurrentGameTime



#include "EQWorldData.h"
void EQWorldData::CurrentGameTime(char* outputBuffer)   // 0x00523c89
{
    char amPmBuffer[12];
    char ordinalBuffer[12];
    char monthName[60];
    char dayName[60];

    char h = Hour;
    if (h == 12) {
        sprintf(amPmBuffer, "%u PM", 12);  // 0x005c5f6c; 0x00611208
    } else if (h == 24) {
        sprintf(amPmBuffer, "%u AM", 12);  // 0x005c5f6c; 0x00611200
    } else if ((unsigned char)h > 12) {
        sprintf(amPmBuffer, "%u PM", (int)(unsigned char)h - 12);  // 0x005c5f6c; 0x00611208
    } else {
        sprintf(amPmBuffer, "%u AM", (int)(unsigned char)h);  // 0x005c5f6c; 0x00611200
    }

    unsigned char d = Day;
    switch (d) {
        case 1: case 21:
            sprintf(ordinalBuffer, "%ust", d);  // 0x005c5f6c; 0x006111e0
            break;
        case 2: case 22:
            sprintf(ordinalBuffer, "%und", d);  // 0x005c5f6c; 0x006111e8
            break;
        case 3: case 23:
            sprintf(ordinalBuffer, "%urd", d);  // 0x005c5f6c; 0x006111f0
            break;
        default:
            sprintf(ordinalBuffer, "%uth", d);  // 0x005c5f6c; 0x006111f8
            break;
    }

    char dow = Day;
    if ((unsigned char)dow > 21)
        dow += (char)0xEB;
    else if ((unsigned char)dow > 14)
        dow += (char)0xF2;
    else if ((unsigned char)dow > 7)
        dow += (char)0xF9;

    switch ((unsigned char)dow) {
        case 1: strcpy(dayName, "Sunday"); break;  // 0x005c63c0; 0x0061119c "Sunday"
        case 2: strcpy(dayName, "Monday"); break;  // 0x005c63c0; 0x006111a4 "Monday"
        case 3: strcpy(dayName, "Tuesday"); break;  // 0x005c63c0; 0x006111ac "Tuesday"
        case 4: strcpy(dayName, "Wednesday"); break;  // 0x005c63c0; 0x006111b4 "Wednesday"
        case 5: strcpy(dayName, "Thursday"); break;  // 0x005c63c0; 0x006111c0 "Thursday"
        case 6: strcpy(dayName, "Friday"); break;  // 0x005c63c0; 0x006111cc "Friday"
        case 7: strcpy(dayName, "Saturday"); break;  // 0x005c63c0; 0x006111d4 "Saturday"
    }

    switch (Month) {
        case 1: strcpy(monthName, "January"); break;  // 0x005c63c0; 0x00611194 "January"
        case 2: strcpy(monthName, "February"); break;  // 0x005c63c0; 0x00611188 "February"
        case 3: strcpy(monthName, "March"); break;  // 0x005c63c0; 0x00611180 "March"
        case 4: strcpy(monthName, "April"); break;  // 0x005c63c0; 0x00611178 "April"
        case 5: strcpy(monthName, "May"); break;  // 0x005c63c0; 0x005fe554 "May"
        case 6: strcpy(monthName, "June"); break;  // 0x005c63c0; 0x00611170 "June"
        case 7: strcpy(monthName, "July"); break;  // 0x005c63c0; 0x00611168 "July"
        case 8: strcpy(monthName, "August"); break;  // 0x005c63c0; 0x00611160 "August"
        case 9: strcpy(monthName, "September"); break;  // 0x005c63c0; 0x00611154 "September"
        case 10: strcpy(monthName, "October"); break;  // 0x005c63c0; 0x0061114c "October"
        case 11: strcpy(monthName, "November"); break;  // 0x005c63c0; 0x00611140 "November"
        case 12: strcpy(monthName, "December"); break;  // 0x005c63c0; 0x00611134 "December"
    }

    sprintf(outputBuffer, "It is %s on %s, the %s day of %s, of the year %d.", amPmBuffer, dayName, ordinalBuffer, monthName, (int)Year);  // 0x005c5f6c; 0x00611100
}
