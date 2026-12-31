#include "CXStr.h"   // first, before any optimize pragma: CXStr's out-of-line ~CXStr / copy ctor take the binary's /Os forms (CXStr checklist item 15)
// CParseTokXML::GetEntityRef (0x005abd00) -- after an '&': reads the entity's name up to ';' and looks it up in the entity table
// (g_0x0062b6a0); true with its character in outChar, false for an empty or unknown name or the end of the text
// (Mac, MMOBUGS EQClasses.h:3654 bool GetEntityRef(char&))
// Source shape: an explicit `if (next != 0)` guard before the search loop, which is a `while`, not a do-while
#pragma optimize("t", on)
#include "CParseTokXML.h"
extern EntityEntry g_0x0062b6a0[];   // the entity table (CParseTokXML_data.cpp)
bool CParseTokXML::GetEntityRef(char& outChar)   // 0x005abd00
{
    CXStr entityName;
    char chBuf;
    int state = 0;
    while (state >= 0) {
        char currentChar;
        char pb = this->PushbackChar;
        if (pb != 0) {
            this->PushbackChar = 0;
            currentChar = pb;
        } else {
            int p = this->Position;
            if (p < this->BufferSize) {
                ++p;
                currentChar = this->Buffer[p - 1];
                this->Position = p;
            } else {
                currentChar = 0;
            }
        }
        chBuf = currentChar;
        switch (state) {
        case 0:
            if (currentChar == 0) return 0;
            if (currentChar == ';') return 0;
            entityName += chBuf; // 0x00577430
            state = 1;
            break;
        case 1:
            if (currentChar == 0) return 0;
            if (currentChar == ';') goto search;
            entityName += chBuf; // 0x00577430
            break;
        }
    }
    return 0;
search:
    {
        int idx = 0;
        char* next = (char*)g_0x0062b6a0[0].name;
        if (next != 0) {
            EntityEntry* p = &g_0x0062b6a0[0];
            EntityEntry* q = p;
            while (q->name != 0) {
                if (entityName.operator==((unsigned char*)p->name) != 0) {   // 0x00576cc0
                    outChar = (char)g_0x0062b6a0[idx].character;
                    return 1;
                }
                next = (char*)q[1].name;
                q++;
                idx++;
                p = q;
            }
        }
        return 0;
    }
}
