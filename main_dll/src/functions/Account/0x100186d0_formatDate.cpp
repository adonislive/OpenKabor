#include "Account.h"

// 0x100186d0 -- a date in words, as "January 5, 2002 (Saturday)"; the text stays until the next call
char * __cdecl formatDate(const struct tm *date)
{
    sprintf(dateText, "%s %d, %d (%s)", monthNames[date->tm_mon], date->tm_mday, date->tm_year + 1900,   // 0x1005e298, 0x10057c44
        dayNames[date->tm_wday]);   // 0x10057bfc
    return dateText;   // 0x1005e298
}
