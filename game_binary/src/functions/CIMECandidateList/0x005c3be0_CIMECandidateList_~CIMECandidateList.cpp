
// 0x005c3be0 CIMECandidateList::~CIMECandidateList (MMOBUGS EQClasses.h:2321): deletes the list window (+0x08, through its vtable's
// deleting destructor, 0x00578d30) when there is one; ~CIMEManager 0x005a8630 calls it before freeing the list
#include "CListWnd.h"   // the list window's class: its virtual destructor ~CListWnd 0x00578d50
#include "CIMECandidateList.h"
#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
CIMECandidateList::~CIMECandidateList()   // 0x005c3be0
{
    delete ListWnd;   // CListWnd's deleting destructor 0x00578d30, through its vtable
}
