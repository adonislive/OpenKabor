// 0x004ff739 /mcicontrol
// __cdecl, 2 params (EQPlayer* unused_param, char* command)

#include <string.h>  // strcpy, strlen, strcat (the real C runtime header)


// indirect imports (CALL dword ptr [iat])
extern "C" __declspec(dllimport) int __stdcall mciSendStringA(const char*, char*, unsigned int, void*);  // 0x005e32cc mciSendStringA
extern "C" __declspec(dllimport) int __stdcall mciGetErrorStringA(int, char*, unsigned int);                 // 0x005e32c4 mciGetErrorStringA


#include "CEverQuest.h"

class EQPlayer;   // Mac / PPC parameter type of do_mcicontrol
// Link-steering item, NOT recovered source: a never-called function that names timeGetTime, so the
// link resolves it at eqgame's place in its DLL's import order; /OPT:REF drops the function itself.
extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime(void);
void tu_context_004ff739_1() { timeGetTime(); }

// 0x004ff739
void do_mcicontrol(EQPlayer* unused_param, char* command)
{
    char returnString[256];
    char message[512];

    strcpy(returnString, "*");  // 0x005c63c0; 0x005fcbb8
    if (strlen(command) > 0) {  // 0x005c69d0
        int mcierr = mciSendStringA(command, returnString, 0x100, 0); // 0x005e32cc
        if (returnString[0] != '*' && returnString[0] != '\0') {
            strcpy(message, "MCI Return:");  // 0x005c63c0; 0x0060dad8
            strcat(message, returnString);  // 0x005c63d0
            g_pEverQuest->dsp_chat(message, 0x111, 1); // 0x00537f99
        }
        if (mcierr != 0) {
            strcpy(returnString, "*");  // 0x005c63c0; 0x005fcbb8
            mciGetErrorStringA(mcierr, returnString, 0x100); // 0x005e32c4
            if (returnString[0] != '*' && returnString[0] != '\0') {
                strcpy(message, "MCI Error:");  // 0x005c63c0; 0x0060dacc
                strcat(message, returnString);  // 0x005c63d0
                g_pEverQuest->dsp_chat(message, 0x111, 1); // 0x00537f99
            }
        }
    }
}
