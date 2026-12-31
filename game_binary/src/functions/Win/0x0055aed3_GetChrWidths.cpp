// 0x0055aed3 GetChrWidths


#include <stdlib.h>  // free, malloc (the real C runtime header)
extern "C" __declspec(dllimport) void* __stdcall SelectObject(void*, void*); // 0x005e3010 SelectObject
extern "C" __declspec(dllimport) int __stdcall GetCharABCWidthsA(void*, unsigned int, unsigned int, void*); // 0x005e3020 GetCharABCWidthsA
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError(void); // 0x005e314c GetLastError

int __cdecl fdebug(const char* fmt, ...);   // definer's C++ declaration; 0x00564b10


struct ABCRec {
    int   abcA;
    unsigned int abcB;
    int   abcC;
};

#pragma optimize("s", on)
int* __cdecl GetChrWidths(struct HDC__* hdc, struct HFONT__* hFont, int defaultPxs)   // 0x0055aed3
{
    ABCRec* abcWidths;
    int* widthsArray;
    void* oldFont;
    int getResult;
    unsigned long lastError;

    if (hFont == 0) {
        fdebug((const char*)((int)"ERROR: font IS NULL IN GetChrWidths!!!\n"));   // 0x00564b10; 0x006264a8
        return 0;
    }

    abcWidths   = (ABCRec*)malloc(0xbf4);  // 0x005c8414
    widthsArray = (int*)   malloc(0x200);  // 0x005c8414

    if (widthsArray == 0) {
        fdebug((const char*)((int)"ERROR: UNABLE TO ALLOCATE MEMORY FOR FONT TABLE!\n"));   // 0x00564b10; 0x00626474
        return 0;
    }

    oldFont = SelectObject(hdc, hFont); // 0x005e3010
    if (oldFont == 0 || oldFont == (void*)-1) {
        fdebug((const char*)((int)"ERROR: UNABLE TO SelectObject FOR FONT!!!! (%ld)\n"), oldFont);   // 0x00564b10; 0x00626408
        return 0;
    }

    getResult = GetCharABCWidthsA(hdc, 0, 0x7f, abcWidths); // 0x005e3020
    lastError = GetLastError(); // 0x005e314c

    if (getResult != 1 || abcWidths == 0) {
        fdebug((const char*)((int)"ERROR: UNABLE TO GET CHAR WIDTHS!  %d, %x  ERROR = %d\n"), getResult, abcWidths, lastError);   // 0x00564b10; 0x0062643c

        int* width = widthsArray;
        int remaining = 0x80;
        do {
            *width = (int)((double)defaultPxs * 0.4);
            width = width + 1;
            remaining = remaining - 1;
        } while (remaining != 0);

        free(abcWidths);  // 0x005c7bed
        return widthsArray;
    }

    {
        ABCRec* p = abcWidths;
        int*    w = widthsArray;
        int     count = 0x80;
        do {
            *w = p->abcA + p->abcC + (int)p->abcB;
            w++;
            p++;
            count--;
        } while (count != 0);
    }
    free(abcWidths);  // 0x005c7bed
    return widthsArray;
}
#pragma optimize("", on)
