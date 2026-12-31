#include "CEverQuest.h"
// 0x0044d7b8 EQ_Guide_Activate
// Mac (__ZN8EQ_Guide8ActivateEv) and PPC (Activate__8EQ_GuideFv) name it as our code does; the file was named
// EQ_Guide_dtor_next, after its place behind the destructor. -- UI button layout keyed on field_8c
// SetRect cached fn-ptr (edi), EQ_Overlay_AddButton (thiscall), CEverQuest global

extern "C" __declspec(dllimport) int __stdcall SetRect(void*, int, int, int, int);  // 0x005e32b0 SetRect

#include "EQ_Overlay.h"

#include "EQ_Guide.h"
// 0x0044d7b8
void EQ_Guide::Activate()   // 0x0044d7b8 (EQ_Overlay slot 1)
{
    int idx;
    int coord;
    int var1c;
    int i;
    Active = 1;

    if (Page == 0) {
        SetRect((char*)ButtonRects[0], 0x77, 0, 0xb3, 0x1e); // 0x005e32b0
        AddButton(0, ButtonRects[0], -1, -1, 0, 0); // 0x0046a401
    }

    if (Page == 1) {
        if (g_pEverQuest->PetitionCount > 0x200)
            g_pEverQuest->PetitionCount = 0x200;
        int count = g_pEverQuest->PetitionCount;
        if (count <= 0xa)
            coord = 0x207;
        else
            coord = (count <= 0x14) ? 0x1a2 : 0x13d;
        idx = 0;
        i = 0;
        if (count > 0) {
            var1c = coord - 0x64;
            do {
                if (i > 9) {
                    coord += 0x65;
                    i = 0;
                    var1c += 0x65;
                }
                int next = i + 1;
                SetRect((char*)ButtonRects[idx], var1c, i * 32, coord, next * 32); // 0x005e32b0
                AddButton((short)idx, ButtonRects[idx], -1, -1, 0, 0); // 0x0046a401
                idx++;
                i = next;
            } while (idx < g_pEverQuest->PetitionCount);
        }
        SetRect((char*)ButtonRects[99], 0x77, 0x122, 0xb3, 0x140); // 0x005e32b0
        AddButton(0x63, ButtonRects[99], -1, -1, 0, 0); // 0x0046a401
    }

    if (Page == 2) {
        idx = 0;
        int c2 = 0;
        do {
            int top = *(volatile int*)&c2;
            SetRect((char*)ButtonRects[idx], 0x77, top, 0xdb, top + 0x19); // 0x005e32b0
            AddButton((short)idx, ButtonRects[idx], -1, -1, 0, 0); // 0x0046a401
            idx++;
            c2 += 0x19;
        } while (c2 < 0x12c);
        SetRect((char*)ButtonRects[98], 0x13b, 0x7d, 0x19f, 0x96); // 0x005e32b0
        AddButton(0x62, ButtonRects[98], -1, -1, 0, 0); // 0x0046a401
    }

    if (Page == 3) {
        SetRect((char*)ButtonRects[0], 0x8b, 0x64, 0xc7, 0x82); // 0x005e32b0
        AddButton(0, ButtonRects[0], -1, -1, 0, 0); // 0x0046a401
        SetRect((char*)ButtonRects[1], 0x13f, 0x64, 0x17b, 0x82); // 0x005e32b0
        AddButton(1, ButtonRects[1], -1, -1, 0, 0); // 0x0046a401
    }

    if (Page == 4) {
        SetRect((char*)ButtonRects[0], 0x77, 0x00, 0xb3, 0x1e); AddButton(0, ButtonRects[0], -1, -1, 0, 0); // 0x0046a401; 0x005e32b0
        SetRect((char*)ButtonRects[1], 0x77, 0x1e, 0xb3, 0x3c); AddButton(1, ButtonRects[1], -1, -1, 0, 0); // 0x0046a401; 0x005e32b0
        SetRect((char*)ButtonRects[2], 0x77, 0x3c, 0xb3, 0x5a); AddButton(2, ButtonRects[2], -1, -1, 0, 0); // 0x0046a401; 0x005e32b0
        SetRect((char*)ButtonRects[3], 0x77, 0x5a, 0xb3, 0x78); AddButton(3, ButtonRects[3], -1, -1, 0, 0); // 0x0046a401; 0x005e32b0
        SetRect((char*)ButtonRects[4], 0x77, 0x78, 0xb3, 0x96); AddButton(4, ButtonRects[4], -1, -1, 0, 0); // 0x0046a401; 0x005e32b0
        SetRect((char*)ButtonRects[5], 0x77, 0x96, 0xb3, 0xb4); AddButton(5, ButtonRects[5], -1, -1, 0, 0); // 0x0046a401; 0x005e32b0
        SetRect((char*)ButtonRects[6], 0x77, 0xb4, 0xb3, 0xd2); AddButton(6, ButtonRects[6], -1, -1, 0, 0); // 0x0046a401; 0x005e32b0

        PrevEntry = -1;
        if (EntryIndex > 0) {
            for (idx = EntryIndex - 1; idx >= 0; idx--) {
                if (Entries[idx].category != 0) {
                    SetRect((char*)ButtonRects[7], 0x77, 0x10e, 0xb3, 0x12c); // 0x005e32b0
                    AddButton(7, ButtonRects[7], -1, -1, 0, 0); // 0x0046a401
                    PrevEntry = idx;
                    break;
                }
            }
        }

        SetRect((char*)ButtonRects[8], 0x121, 0x10e, 0x15d, 0x12c); // 0x005e32b0
        AddButton(8, ButtonRects[8], -1, -1, 0, 0); // 0x0046a401

        NextEntry = -1;
        if (EntryIndex + 1 < 0xc) {
            for (idx = EntryIndex + 1; idx < 0xc; idx++) {
                if (Entries[idx].category != 0) {
                    SetRect((char*)ButtonRects[9], 0x1cb, 0x10e, 0x207, 0x12c); // 0x005e32b0
                    AddButton(9, ButtonRects[9], -1, -1, 0, 0); // 0x0046a401
                    NextEntry = *(volatile int*)&idx;
                    break;
                }
            }
        }

        SetRect((char*)ButtonRects[10], 0xbd, 0x00, 0xd1, 0x1e); // 0x005e32b0
        SetRect((char*)ButtonRects[11], 0xbd, 0x1e, 0xd1, 0x3c); // 0x005e32b0
        SetRect((char*)ButtonRects[12], 0xbd, 0x3c, 0xd1, 0x5a); // 0x005e32b0
        SetRect((char*)ButtonRects[13], 0xbd, 0x5a, 0xd1, 0x78); // 0x005e32b0
        SetRect((char*)ButtonRects[14], 0xbd, 0x78, 0xd1, 0x96); // 0x005e32b0
        SetRect((char*)ButtonRects[15], 0xbd, 0x96, 0xd1, 0xb4); // 0x005e32b0
        SetRect((char*)ButtonRects[16], 0xbd, 0xb4, 0xd1, 0xd2); // 0x005e32b0
        SetRect((char*)ButtonRects[17], 0xbd, 0xc3, 0xd1, 0xe1); // 0x005e32b0
        SetRect((char*)ButtonRects[18], 0xbd, 0xd2, 0xd1, 0xf0); // 0x005e32b0
        SetRect((char*)ButtonRects[19], 0xbd, 0xe1, 0xd1, 0xff); // 0x005e32b0
    }
}
