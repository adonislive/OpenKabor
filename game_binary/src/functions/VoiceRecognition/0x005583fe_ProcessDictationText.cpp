// 0x005583fe ProcessDictationText: appends the spoken text to the chat input; VDctNotifySink::TextChanged 0x005586fc calls it (the exe's "EverQuestObject is NULL in TextChanged"; our earlier name ProcessClipboardText)

#include <stdio.h>  // sprintf (the real C runtime header)
#include <string.h>  // strlen, strncat (the real C runtime header)
struct VCP;

struct VCPVtbl {
    char pad00[0x0c];
    int (__stdcall *m0c)(VCP*);
    int (__stdcall *m10)(VCP*);
    int (__stdcall *m14)(VCP*, unsigned int, int, char**);
    char pad18[0x30 - 0x18];
    int (__stdcall *m30)(VCP*, unsigned int*, int*, int*, unsigned int*);
};

struct VCP {
    VCPVtbl* vtbl;
};

#include "CEverQuest.h"
extern "C" char strings_FailedToLockVDctSBuffer[];   // 0x0062523c
extern "C" char g_0x0060449c[];   // 0x0060449c

extern "C" int g_0x008063dc;            // clipboard guard
extern "C" VCP* g_0x008063e4;           // VoiceCommandProcessor
extern "C" char g_0x0079856c;           // InChatMode byte

extern "C" inline int __cdecl EQTRACE(...) { return 0; }   // 0x00402314 EQTRACE -- own pick-any copy
extern "C" int __cdecl clearDictationData(int, int, int);           // 0x0055837f
extern "C" __declspec(dllimport) void __stdcall CoTaskMemFree(void*);             // 0x005e3414 CoTaskMemFree

int __stdcall ProcessDictationText(int p1)   // 0x005583fe
{
    int zero = 0;
    unsigned int clipboardFormat;
    unsigned int clipboardSize;
    int clipboardDataSize;
    int formatInfo;
    char* clipboardText[2];
    int result;
    int hr;
    int textLength;
    int inputLength;

    if (g_0x008063dc == zero) {
        EQTRACE(strings_FailedToLockVDctSBuffer + 216);   // 0x00402314; 0x00625314
        return clearDictationData(zero, 0x0fffffff, zero);   // 0x0055837f
    }
    if (g_pEverQuest == (CEverQuest*)zero) {
        EQTRACE(strings_FailedToLockVDctSBuffer + 176);   // 0x00402314; 0x006252ec
        return clearDictationData(zero, 0x0fffffff, zero);   // 0x0055837f
    }

    result = g_0x008063e4->vtbl->m0c(g_0x008063e4);
    if (result >= zero) {
        hr = g_0x008063e4->vtbl->m30(g_0x008063e4, &clipboardFormat,
                    &clipboardDataSize, &formatInfo, &clipboardSize);
        if (hr >= zero) {
            clipboardText[0] = (char*)zero;
            if (clipboardFormat < clipboardSize) {
                int avail = (int)(clipboardSize - clipboardFormat);
                EQTRACE(strings_FailedToLockVDctSBuffer + 96, formatInfo, clipboardSize,   // 0x00402314; 0x0062529c
                    clipboardFormat, clipboardDataSize,
                    strlen(g_pEverQuest->InputBuffer));  // 0x005c69d0
                hr = strlen(g_pEverQuest->InputBuffer);  // 0x005c69d0
                textLength = hr - avail;
                if (textLength >= 0 && hr > zero) {
                    g_pEverQuest->InputBuffer[textLength] = (char)zero;
                    g_pEverQuest->UpdateChatIndex(0xf4240); // 0x00536bae
                }
            } else {
                hr = g_0x008063e4->vtbl->m14(g_0x008063e4, clipboardFormat,
                            (int)(clipboardDataSize - clipboardFormat), clipboardText);
                if (hr >= zero) {
                    if (g_0x0079856c == zero) {
                        hr = strlen(clipboardText[0]);  // 0x005c69d0
                        inputLength = strlen(g_pEverQuest->InputBuffer);  // 0x005c69d0
                        EQTRACE(strings_FailedToLockVDctSBuffer + 76, clipboardText[0]);   // 0x00402314; 0x00625288
                        if (inputLength + hr < 0x840) {
                            sprintf(g_pEverQuest->InputBuffer, g_0x0060449c,  // 0x005c5f6c; 0x0060449c
                                g_pEverQuest->InputBuffer, clipboardText[0]);
                        } else if (0x83f - inputLength > zero) {
                            strncat(g_pEverQuest->InputBuffer, clipboardText[0],  // 0x005c9ee0
                                0x83f - inputLength);
                        }
                        g_pEverQuest->UpdateChatIndex(0xf4240); // 0x00536bae
                    }
                } else {
                    EQTRACE(strings_FailedToLockVDctSBuffer + 56);   // 0x00402314; 0x00625274
                }
                if (clipboardText[0] != (char*)zero) {
                    CoTaskMemFree(clipboardText[0]); // 0x005e3414
                }
            }
        } else {
            EQTRACE(strings_FailedToLockVDctSBuffer + 32);   // 0x00402314; 0x0062525c
        }
        result = g_0x008063e4->vtbl->m10(g_0x008063e4);
    } else {
        EQTRACE(strings_FailedToLockVDctSBuffer);   // 0x00402314; 0x0062523c
    }
    return result;
}
