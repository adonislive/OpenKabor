#include "CListWnd.h"
#include "CRaidWnd.h"
// 0x00430a5f CRaidWnd_ChangePosition
// __thiscall, this=ESI, RET 0x14, __EH_prolog SEH frame, 4 CXStr locals.


int __cdecl fdebug(const char* fmt, ...);   // definer's C++ declaration; 0x00564b10

#include "CXStr.h"



void CRaidWnd::ChangePosition(char* name, int groupNum, int p3, short p4, bool p5)   // 0x00430a5f
{
    if ((int)SidlPiece) {
        CXStr a, b, c, d;
        int idx;

        if (groupNum == -1) {
            idx = FindIndexNotInGroupList(name); // 0x00431d89
            if (idx != -1) {
                a = NotInGroupPlayerList->GetItemText(idx, 1);   // CXStr::operator=(const CXStr&) 0x00576140 ; 0x00578ed0
                b = NotInGroupPlayerList->GetItemText(idx, 2);   // CXStr::operator=(const CXStr&) 0x00576140 ; 0x00578ed0
                c = NotInGroupPlayerList->GetItemText(idx, 3);   // CXStr::operator=(const CXStr&) 0x00576140 ; 0x00578ed0
                d = NotInGroupPlayerList->GetItemText(idx, 4);   // CXStr::operator=(const CXStr&) 0x00576140 ; 0x00578ed0
            } else {
                goto fail;
            }
        } else {
            idx = FindPlayerIndexInGroup(name, groupNum); // 0x00431e43
            if (idx != -1) {
                a = PlayerList->GetItemText(idx, 1);   // CXStr::operator=(const CXStr&) 0x00576140 ; 0x00578ed0
                b = PlayerList->GetItemText(idx, 2);   // CXStr::operator=(const CXStr&) 0x00576140 ; 0x00578ed0
                c = PlayerList->GetItemText(idx, 3);   // CXStr::operator=(const CXStr&) 0x00576140 ; 0x00578ed0
                d = PlayerList->GetItemText(idx, 4);   // CXStr::operator=(const CXStr&) 0x00576140 ; 0x00578ed0
            } else {
                goto fail;
            }
        }

        RemovePlayerFromList(a.operator char*(), groupNum); // 0x004305fc
        AddPlayertoList(d.operator char*(), a.operator char*(),   // 0x0042fffa
                                     c.operator char*(), b.operator char*(),
                                     p3, p4, p5);
        goto done;
    fail:
        fdebug((const char*)((int)"CRaidWnd::ChangePosition - player not found, currGroup = %d , %s"), groupNum, name);   // 0x00564b10; 0x005fe1ec
    done:;
    }
}
