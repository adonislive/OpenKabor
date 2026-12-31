extern int g_0x0062aa3c; // best guess: null_00000006h_0062aa3c
extern "C" int g_0x00809cb8;  // best guess: g_ltEntityMapping

// 0x00581de0 CStmlWnd::ParseAmpersand (MMOBUGS bool ParseAmpersand(CXStr, char*) const)

#include "CXStr.h"
struct CXStr_de0 {
    int* rep;
    ~CXStr_de0() {
        if (rep) ((CXStr*)this)->FreeRep((int)(rep)); // 0x00575dc0
    }
};

struct HtmlEntity_de0 {
    CXStr_de0 name;
    char value;
    char pad[3];
};


#pragma optimize("t", on)
#include "CStmlWnd.h"
bool CStmlWnd::ParseAmpersand(CXStr entityName, char* outCharacter) const   // 0x00581de0
{
    HtmlEntity_de0* table = (HtmlEntity_de0*)&g_0x00809cb8;
    for (int i = 0; i < g_0x0062aa3c; i++) {
        if (((CXStr*)(&entityName))->operator==(*(CXStr*)(&table[i].name))) { // 0x00576a70
            *outCharacter = table[i].value;
            return true;
        }
    }
    return false;
}
#pragma optimize("", on)
