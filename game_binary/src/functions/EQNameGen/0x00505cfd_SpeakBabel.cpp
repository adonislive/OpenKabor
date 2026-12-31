#include <string.h>  // strcpy, strlen, strcat, strncat, _stricmp (the real C runtime header)
#include <ctype.h>  // isalpha, isdigit (the real C runtime header)
// 0x00505cfd SpeakBabel
// Mac __Z10SpeakBabelPcS_hhi, PPC SpeakBabel__FPcPcUcUci; the old label was EQ::SpeakBabel (no class EQ in our code). __cdecl.

extern "C" {
char g_0x0062ffe0[];
}

char __cdecl BadWord(char* str, int len);   // definer's C++ declaration; 0x00505b7f
#include "EQMisc.h"
extern "C" char  __cdecl isVowel(char);                      // 0x00505a6c
char RandomVowel();   // definer's C++ declaration; 0x00505cd4

#include "CEverQuest.h"
union GrabFirstWord_u { char* (CEverQuest::*m)(char*, char*); char* (__fastcall* f)(CEverQuest* thisp, char* edxp, char* src, char* dest); };   // 0x00545aae: the member, called as before (eq in ECX, cur in EDX)

#pragma optimize("s", on)
extern "C" void __cdecl SpeakBabel(char* originalText, char* outputText,   // 0x00505cfd
    unsigned char languageId, unsigned char languageProficiency, int allowProfanity)
{
    char bigBuf[256000];
    char babelBuf[256000];
    struct { char wordBuf[16]; union { int run; char* cur; } u; } v;
    int textLen;
    int outputLength;
    int charIndex;
    char* out = outputText;

    if (out != 0 && originalText != 0) {
    if (languageProficiency <= 99 || allowProfanity == 0) {

    *out = '\0';
    outputLength = 0;
    v.u.run = 0;
    charIndex = 0;
    short textLenS;
    if ((unsigned int)strlen(originalText) > 0x3e7ff)  // 0x005c69d0
    {
        textLenS = (short)0xe7ff;
        charIndex = 0;
    }
    else {
        textLenS = (short)strlen(originalText);  // 0x005c69d0
        charIndex = 0;
    }
    textLen = textLenS;
    if (out == 0) return;

    if (textLen > charIndex) {
        unsigned char* cc = (unsigned char*)originalText;
        unsigned char* bufferOffset = (unsigned char*)babelBuf - (int)originalText;
        outputLength = textLen;
        do {
            unsigned char b;
            if (charIndex == 0 || charIndex == textLen - 1)
                goto L_boundary;
            {
                if (isalpha(*cc) != 0) goto L_copy;  // 0x005c854e
                b = *cc;
                if (b == 0x12) goto L_copy;
                if (b == 0x20 || v.u.run == 0xf) {
                L_space:
                    v.u.run = 0;
                    bufferOffset[(int)cc] = 0x20;
                    goto L_next;
                }
                if (b != 0x27 && originalText[charIndex + 1] != ' '
                        && isalpha(b) == 0  // 0x005c854e
                        && isdigit(*cc) == 0)  // 0x005c85a4
                    goto L_space;
                if (isdigit(*cc) != 0  // 0x005c85a4
                        && originalText[charIndex - 1] != ' '
                        && originalText[charIndex + 1] != ' ') {
                    if (isdigit((unsigned char)originalText[charIndex - 1]) == 0  // 0x005c85a4
                            && isdigit((unsigned char)originalText[charIndex + 1]) == 0) {  // 0x005c85a4
                        v.u.run = 0;
                        bufferOffset[(int)cc] = 0x20;
                        goto L_next;
                    }
                }
                bufferOffset[(int)cc] = *cc;
                v.u.run++;
                goto L_next;
            }
        L_copy:
            bufferOffset[(int)cc] = *cc;
            v.u.run++;
            goto L_next;
        L_boundary:
            bufferOffset[(int)cc] = *cc;
        L_next:
            charIndex++;
            cc++;
        } while (charIndex < textLen);
    }
    babelBuf[outputLength] = '\0';

    {
        v.u.cur = babelBuf;
        unsigned int wlen = strlen(babelBuf);  // 0x005c69d0
        while (wlen > 0) {
            char* cur = v.u.cur;
            if (*cur == 0x12) {
                unsigned int k = 1;
                unsigned char nextChar = cur[1];
                while (nextChar != 0 && nextChar != 0x12) {
                    k = k + 1;
                    nextChar = cur[k];
                }
                char* end = cur + k;
                if (*end != 0x12) {
                    *cur = 0x51;
                } else {
                    strncat(out, cur, k + 1);  // 0x005c9ee0
                    strcat(out, " ");  // 0x005c63d0; 0x005fbefc
                    v.u.cur = end + 1;
                }
            } else {
                CEverQuest* eq = g_pEverQuest;
                GrabFirstWord_u gw;   // 0x00545aae
                gw.m = &CEverQuest::GrabFirstWord;
                v.u.cur = gw.f(eq, cur, cur, bigBuf);
                if (strlen(bigBuf) == 0) {  // 0x005c69d0
                    strncpy_terminated(v.wordBuf, v.u.cur, 0xf);   // 0x004ef43b
                    v.u.cur = v.u.cur + strlen(v.wordBuf);  // 0x005c69d0
                } else {
                    strncpy_terminated(v.wordBuf, bigBuf, 0xf);   // 0x004ef43b
                }

                if (allowProfanity == 0) {
                    short slen = (short)strlen(v.wordBuf);  // 0x005c69d0
                    if (slen > 0) {
                        int wl = slen;
                        if (BadWord(v.wordBuf, wl) != 0) {   // 0x00505b7f
                            for (int i = 0; i < wl; i++)
                                v.wordBuf[i] = (char)(RandNbr() % 0x1a) + 0x60;
                            if (wl > 0) goto L_append;
                            goto L_append;
                        }
                    }
                }

                {
                    unsigned char pct = (unsigned char)number_percent();
                    if (pct > languageProficiency) {
                        if ((short)strlen(v.wordBuf) < 8) {  // 0x005c69d0
                            if (_stricmp(v.wordBuf, "I") == 0) { strcpy(v.wordBuf, "me"); goto L_mangle; }  // 0x005c63c0; 0x005ca3d0; 0x0060fa44; 0x0060e378
                            if (_stricmp(v.wordBuf, "I'") == 0) { strcpy(v.wordBuf, "me"); goto L_mangle; }  // 0x005c63c0; 0x005ca3d0; 0x0060fcec; 0x0060e378
                            if (_stricmp(v.wordBuf, "my") == 0) { strcpy(v.wordBuf, "me"); goto L_mangle; }  // 0x005c63c0; 0x005ca3d0; 0x0060e37c; 0x0060e378
                            if (_stricmp(v.wordBuf, "let's") == 0) { strcpy(v.wordBuf, "we"); goto L_mangle; }  // 0x005c63c0; 0x005ca3d0; 0x0060fce4; 0x0060f9fc
                            if (_stricmp(v.wordBuf, "we'll") == 0) { strcpy(v.wordBuf, "we"); goto L_mangle; }  // 0x005c63c0; 0x005ca3d0; 0x0060fcdc; 0x0060f9fc
                            if (_stricmp(v.wordBuf, "they'll") == 0) { strcpy(v.wordBuf, "them"); goto L_mangle; }  // 0x005c63c0; 0x005ca3d0; 0x0060fcd4; 0x0060fccc
                            if (_stricmp(v.wordBuf, "it's") == 0) { strcpy(v.wordBuf, "it"); goto L_mangle; }  // 0x005c63c0; 0x005ca3d0; 0x0060fcc4; 0x0060fcbc
                            if (_stricmp(v.wordBuf, "its") == 0) { strcpy(v.wordBuf, "it"); goto L_mangle; }  // 0x005c63c0; 0x005ca3d0; 0x0060fcc0; 0x0060fcbc
                            if (_stricmp(v.wordBuf, "went") == 0) { strcpy(v.wordBuf, "did go"); goto L_mangle; }  // 0x005c63c0; 0x005ca3d0; 0x0060fcb4; 0x0060fcac
                            if (_stricmp(v.wordBuf, "a") == 0) goto L_set62;  // 0x005ca3d0; 0x0060cbb8
                            if (_stricmp(v.wordBuf, "am") == 0) goto L_set62;  // 0x005ca3d0; 0x0060faa0
                            if (_stricmp(v.wordBuf, "an") == 0) goto L_set62;  // 0x005ca3d0; 0x0060fb20
                            if (_stricmp(v.wordBuf, "to") == 0) goto L_set62;  // 0x005ca3d0; 0x0060fca8
                            if (_stricmp(v.wordBuf, "or") == 0) goto L_set62;  // 0x005ca3d0; 0x0060fa88
                            if (_stricmp(v.wordBuf, "do") == 0) goto L_set62;  // 0x005ca3d0; 0x0060fca4
                            if (_stricmp(v.wordBuf, "the") == 0) goto L_set62;  // 0x005ca3d0; 0x0060fca0
                            if (_stricmp(v.wordBuf, "and") == 0) goto L_set62;  // 0x005ca3d0; 0x0060fc9c
                            if (_stricmp(v.wordBuf, "are") == 0) goto L_set62;  // 0x005ca3d0; 0x0060fc98
                            if (_stricmp(v.wordBuf, "was") == 0) goto L_set62;  // 0x005ca3d0; 0x0060fc94
                            if (_stricmp(v.wordBuf, "has") == 0) goto L_set62;  // 0x005ca3d0; 0x0060fc90
                            if (_stricmp(v.wordBuf, "were") == 0) goto L_set62;  // 0x005ca3d0; 0x0060fc88
                            if (_stricmp(v.wordBuf, "that") == 0) goto L_set62;  // 0x005ca3d0; 0x0060fc80
                            if ((int)((int)pct - (int)languageProficiency) <= 0x14)
                                goto L_mangle;
                            if (_stricmp(v.wordBuf, "of") == 0) goto L_set62;  // 0x005ca3d0; 0x0060fc7c
                            if (_stricmp(v.wordBuf, "is") == 0) goto L_set62;  // 0x005ca3d0; 0x0060f8e4
                            if (_stricmp(v.wordBuf, "his") == 0) { strcpy(v.wordBuf, "him"); goto L_mangle; }  // 0x005c63c0; 0x005ca3d0; 0x0060fc78; 0x0060fc74
                            if (_stricmp(v.wordBuf, "best") == 0)  // 0x005ca3d0; 0x0060fc6c
                                strcpy(v.wordBuf, "more better");  // 0x005c63c0; 0x0060fc60
                        }
                    }
                }

                goto L_mangle;
            L_set62:
                strcpy(v.wordBuf, g_0x0062ffe0);  // 0x005c63c0
                goto L_mangle;
            L_mangle:
                {
                    short mlen;
                    int i;
                    mlen = (short)strlen(v.wordBuf);  // 0x005c69d0
                    if (mlen > 0) {
                        outputLength = mlen;
                        for (i = 0; i < outputLength; i++) {
                            char* p = &v.wordBuf[i];
                            if (isalpha((unsigned char)v.wordBuf[i]) == 0) continue;  // 0x005c854e
                            if (number_percent() <= 0x28) continue;
                            unsigned char pc = (unsigned char)number_percent();
                            if (pc <= 5) continue;
                            if ((int)pc <= (int)languageProficiency + 10) continue;
                            if (pc > 0x62 && i > 0 && v.wordBuf[i - 1] != ' ' && p[1] != ' ') {
                                *p = ' ';
                                continue;
                            }
                            if ((int)pc - (int)languageProficiency > 0x1e) {
                                *p = (char)(RandNbr() % 0x1a) + 0x60;
                            } else if (isVowel(*p) != 0) {   // 0x00505a6c
                                *p = RandomVowel();   // 0x00505cd4
                            } else {
                                do {
                                    *p = (char)(RandNbr() % 0x19) + 0x61;
                                } while (isVowel(*p) != 0);   // 0x00505a6c
                            }
                        }
                        if (strlen(v.wordBuf) > 0) {  // 0x005c69d0
                        L_append:
                            if (strlen(out) > 0)  // 0x005c69d0
                                strcat(out, v.wordBuf);  // 0x005c63d0
                            else
                                strcpy(out, v.wordBuf);  // 0x005c63c0
                            if (out[strlen(out) - 1] != ' ')  // 0x005c69d0
                                strcat(out, " ");  // 0x005c63d0; 0x005fbefc
                        }
                    }
                }
            }
            wlen = strlen(v.u.cur);  // 0x005c69d0
        }
    }

    {
        int lastIdx = (int)strlen(originalText) - 1;  // 0x005c69d0
        if (lastIdx > 0 && strlen(out) > 0) {  // 0x005c69d0
            unsigned char* lastCh = (unsigned char*)(originalText + lastIdx);
            if (isalpha(*lastCh) == 0 && isdigit(*lastCh) == 0) {  // 0x005c85a4; 0x005c854e
                out[strlen(out) - 2] = *lastCh;  // 0x005c69d0
            }
            out[strlen(out) - 1] = '\0';  // 0x005c69d0
            char tempChar = *out;
            int upperChar;
            if (tempChar >= 0x61 && tempChar <= 0x7a)
                upperChar = tempChar - 0x20;
            else
                upperChar = tempChar;
            *out = (char)upperChar;
        }
    }
    } else {
        strcpy(out, originalText);  // 0x005c63c0
    }
    }
}
#pragma optimize("", on)
