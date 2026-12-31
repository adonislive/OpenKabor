#include "CStmlWnd.h"
#include "CHelpWnd.h"

// 0x0041f6ef CHelpWnd::SetFile
// Mac: CHelpWnd::SetFile(char*)
// Pattern from twin: 0x0041f7c4 CHelpWnd::WndNotification (same TU = HelpWnd.cpp)

extern "C" char* strcpy(char*, const char*);

#include "CXStr.h"



void CHelpWnd::SetFile(char* fileName)   // 0x0041f6ef
{
    strcpy((char*)&SzFile, fileName);
    if (Display) {
        Display->LoadPage(CXStr(fileName), (ESTMLTargetValue)0, 0);   // 0x005889b0
    }
}
