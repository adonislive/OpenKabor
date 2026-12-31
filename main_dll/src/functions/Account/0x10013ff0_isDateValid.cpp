#include "Account.h"

// 0x10013ff0 -- true when text is a date: month, day and year (two, two and four digits) with '/', '-' or '.' between them, from 1900 to 2100
bool __cdecl isDateValid(const char *text)
{
    char copy[0x10];
    char *part;
    int month;
    int day;
    int year;

    strcpy(copy, text);
    if (strlen(copy) == 0)
        return false;
    part = strtok(copy, "//-.");
    if (part == 0 || strlen(part) != 2 || !isdigit(part[0]) || !isdigit(part[1]))
        return false;
    month = atoi(part);
    part = strtok(0, "//-.");
    if (part == 0 || strlen(part) != 2 || !isdigit(part[0]) || !isdigit(part[1]))
        return false;
    day = atoi(part);
    part = strtok(0, "//-.");
    if (part == 0 || strlen(part) != 4 || !isdigit(part[0]) || !isdigit(part[1]) || !isdigit(part[2]) || !isdigit(part[3]))
        return false;
    year = atoi(part);
    if (month == 0 || month > 12 || day == 0 || day > 31 || year < 1900 || year > 2100)
        return false;
    return true;
}
