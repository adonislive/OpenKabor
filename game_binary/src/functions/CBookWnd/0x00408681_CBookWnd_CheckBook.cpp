
// 0x00408681 CBookWnd_CheckBook


#include <string.h>  // strncpy (the real C runtime header)

#include "CBookWnd.h"
bool CBookWnd::CheckBook(const char* book)   // 0x00408681
{
    const char** p = &LastBook;
    if (book == *p) {
        *p = 0;
        return false;
    }
    *p = book;
    strncpy(BookTitle, book, 0x3FF);  // 0x005c6f90
    return true;
}
