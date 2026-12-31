#include "CStmlWnd.h"
#include <stdlib.h>  // atoi (the real C runtime header)
#include "Interlocked.h"


#include "CXStr.h"
#pragma optimize("t", on)
#pragma optimize("", on)   // CXStr_5887f0 in the default state, so its dtor's copy is the binary's ~CXStr 0x00402247
typedef CXStr CXStr_5887f0;   // was a local stand-in (ctor / copy / dtor / operator[] / GetLength; ??1CXStr_5887f0 a second name at 0x00402247)
inline char CharAt(CXStr& s, int idx) {   // 0x005887f0
    if (s.rep == 0)
        return 0;
    if (idx >= ((int*)s.rep)[2])
        return 0;
    if (((int*)s.rep)[3] == 0)
        return ((char*)s.rep)[idx + 0x14];
    return (char)s.GetChar(idx); // 0x00576210
}
inline int TextLength(CXStr& s) { return s.rep ? ((int*)s.rep)[2] : 0; }   // 0x005887f0
#pragma optimize("t", on)   // back to the file's state after it

// 0x005887f0 CStmlWnd::ActivateLinkWndNotify (Mac, MMOBUGS ActivateLinkWndNotify(SLinkInfo)): splits the link's text at the first comma
// into a message id and a parameter and, when the parent allows the link (IsLinkActive 0x00589130), sends the parent that message with the
// parameter (WndNotification, slot 33, CXWnd's 0x00575470)
struct StmlCommand_5887f0 {
    int type;
    int flags;
    CXStr_5887f0 str;
    int arg4;
};



void CStmlWnd::ActivateLinkWndNotify(StmlCommand_5887f0 cmd)
{
    char idBuffer[12];
    CXStr_5887f0 workingStr = cmd.str;
    CXStr_5887f0 paramStr;
    int charIndex = 0;

    while (true) {
        if (CharAt(workingStr, charIndex) == ',')   // 0x005887f0
            break;
        if (TextLength(workingStr) <= charIndex)   // 0x005887f0
            break;
        idBuffer[charIndex] = CharAt(workingStr, charIndex);   // 0x005887f0
        charIndex++;
    }

    idBuffer[charIndex] = 0;
    charIndex++;
    paramStr = ((CXStr*)(&workingStr))->Mid(charIndex, -1); // 0x00576140 ; 0x004136d5

    char r = (this->*(char (CStmlWnd::*)(StmlCommand_5887f0))&CStmlWnd::IsLinkActive)(cmd);   // 0x00589130 (left on purpose: called with this file's StmlCommand_5887f0, the definer's StmlCmd_589130 layout)
    if (r != 0) {
        CXWnd* obj = ParentWnd;
        if (obj != 0) {
            obj->WndNotification(this, atoi(idBuffer), ((CXStr*)(&paramStr))->operator char*());  // 0x005c67f6; 0x00577e80
        }
    }
}

#pragma optimize("", on)
