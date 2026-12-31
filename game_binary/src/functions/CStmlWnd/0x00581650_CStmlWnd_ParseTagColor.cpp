// 0x00581650 CStmlWnd::ParseTagColor (Mac ParseTagColor(CXStr, unsigned long*) const)
// member function: (CXStr colorText, unsigned long* outputColor)
// Parses "#RRGGBB" hex (top) or matches named colors through a chain of CXStr::operator== 0x00576cc0 calls.

#include <stdlib.h>  // strtoul (the real C runtime header)

#include "CXStr.h"
struct CXStrRep_cv {
    int rc;        // +0x0
    int alloc;     // +0x4
    int len;       // +0x8
    int typ;       // +0xc
    int f10;       // +0x10
    char d[1];     // +0x14
};

struct CXStr_cv {
    CXStrRep_cv* rep;
    CXStr_cv() : rep(0) {}
    ~CXStr_cv() { if (rep) ((CXStr*)this)->FreeRep((int)rep); rep = 0; } // 0x00575dc0
};


#pragma optimize("s", off)
#pragma optimize("t", on)
#include "CStmlWnd.h"
extern "C" char strings_AQUA[];   // 0x0062aa68
void CStmlWnd::ParseTagColor(CXStr colorText, unsigned long* outputColor) const   // 0x00581650
{
    if ((*(CXStr_cv*)&colorText).rep != 0 && (*(CXStr_cv*)&colorText).rep->len > 0) {
        char fc;
        if ((*(CXStr_cv*)&colorText).rep->typ == 0) fc = (*(CXStr_cv*)&colorText).rep->d[0];
        else fc = ((CXStr*)(&colorText))->GetChar(0); // 0x00576210
        if (fc == '#') {
            CXStr hexBuffer;   // the real CXStr (0x00402247)
            for (int i = 2; i < 8; i += 2) {
                int j = i - 1;
                char c1;
                if ((*(CXStr_cv*)&colorText).rep == 0)
                    c1 = 0;
                else if (j >= (*(CXStr_cv*)&colorText).rep->len)
                    c1 = 0;
                else
                    c1 = ((*(CXStr_cv*)&colorText).rep->typ == 0) ? (*(CXStr_cv*)&colorText).rep->d[j] : ((CXStr*)(&colorText))->GetChar(j); // 0x00576210
                ((CXStr*)(&hexBuffer))->operator+=(c1); // 0x00577430
                char c2;
                if ((*(CXStr_cv*)&colorText).rep == 0)
                    c2 = 0;
                else if (i >= (*(CXStr_cv*)&colorText).rep->len)
                    c2 = 0;
                else
                    c2 = ((*(CXStr_cv*)&colorText).rep->typ == 0) ? (*(CXStr_cv*)&colorText).rep->d[i] : ((CXStr*)(&colorText))->GetChar(i); // 0x00576210
                ((CXStr*)(&hexBuffer))->operator+=(c2); // 0x00577430
            }
            char* endp;
            *outputColor = strtoul(((CXStr*)(&hexBuffer))->operator char*(), &endp, 16) | 0xff000000;  // 0x005cb99a; 0x00577e80
            goto done;
        }
    }
    if (((CXStr*)(&colorText))->operator==((unsigned char*)(strings_AQUA + 116))) *outputColor = 0xff000000;   // 0x0062aadc
    else if (((CXStr*)(&colorText))->operator==((unsigned char*)("SILVER"))) *outputColor = 0xffc0c0c0;   // 0x00600b40
    else if (((CXStr*)(&colorText))->operator==((unsigned char*)(strings_AQUA + 108)) || ((CXStr*)(&colorText))->operator==((unsigned char*)(strings_AQUA + 100))) *outputColor = 0xff808080;   // 0x0062aad4; 0x0062aacc
    else if (((CXStr*)(&colorText))->operator==((unsigned char*)(strings_AQUA + 92))) *outputColor = 0xffffffff;   // 0x0062aac4
    else if (((CXStr*)(&colorText))->operator==((unsigned char*)(strings_AQUA + 84))) *outputColor = 0xff800000;   // 0x0062aabc
    else if (((CXStr*)(&colorText))->operator==((unsigned char*)(strings_AQUA + 80))) *outputColor = 0xffff0000;   // 0x0062aab8
    else if (((CXStr*)(&colorText))->operator==((unsigned char*)(strings_AQUA + 72))) *outputColor = 0xff800080;   // 0x0062aab0
    else if (((CXStr*)(&colorText))->operator==((unsigned char*)(strings_AQUA + 64))) *outputColor = 0xffff00ff;   // 0x0062aaa8
    else if (((CXStr*)(&colorText))->operator==((unsigned char*)(strings_AQUA + 56))) *outputColor = 0xff008000;   // 0x0062aaa0
    else if (((CXStr*)(&colorText))->operator==((unsigned char*)(strings_AQUA + 48))) *outputColor = 0xff00ff00;   // 0x0062aa98
    else if (((CXStr*)(&colorText))->operator==((unsigned char*)(strings_AQUA + 40))) *outputColor = 0xff808000;   // 0x0062aa90
    else if (((CXStr*)(&colorText))->operator==((unsigned char*)(strings_AQUA + 32))) *outputColor = 0xffffff00;   // 0x0062aa88
    else if (((CXStr*)(&colorText))->operator==((unsigned char*)(strings_AQUA + 24))) *outputColor = 0xff000080;   // 0x0062aa80
    else if (((CXStr*)(&colorText))->operator==((unsigned char*)(strings_AQUA + 16))) *outputColor = 0xff0000ff;   // 0x0062aa78
    else if (((CXStr*)(&colorText))->operator==((unsigned char*)(strings_AQUA + 8))) *outputColor = 0xff008080;   // 0x0062aa70
    else if (((CXStr*)(&colorText))->operator==((unsigned char*)(strings_AQUA))) *outputColor = 0xff00ffff;   // 0x0062aa68
done: ;
}
#pragma optimize("", on)
