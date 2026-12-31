#include <string.h>  // strcpy, strlen (the real C runtime header)
#include <ctype.h>  // isalpha (the real C runtime header)
extern int g_0x0079976c; // best guess: null_00000000h_0079976c
// 0x005063a9 HearBabel
// An if / else and || chain (no goto chain).

#include "EQMisc.h"
extern "C" char isVowel(char);   // 0x00505a6c
char RandomVowel();   // definer's C++ declaration; 0x00505cd4

void __cdecl HearBabel(char* text, char* output, unsigned char skillLevel)   // 0x005063a9
{
    int srcIndex = 0;
    short destIndex;
    int remaining;
    int len;
    short length;
    if (output != (char*)0 && text != (char*)0) {
        length = (short)((int)strlen((const char*)((int)text)));  // 0x005c69d0
        destIndex = 0;
        if (skillLevel <= 99 && g_Gibberish != 0) {   // 0x0079976c
            char toggle = 0;
            if (0 < length) {
                len = (int)length;
                remaining = len;
                unsigned int value;
                do {
                    unsigned char srcChar = text[srcIndex];
                    if (srcChar == 0x12) {
                        toggle = (char)(toggle == 0);
                    }
                    value = (unsigned int)isalpha((int)srcChar);  // 0x005c854e
                    if (value == 0 || toggle != 0 || number_percent() <= 0x32) {
                        output[destIndex] = text[srcIndex];
                    } else {
                        value = (unsigned int)number_percent();
                        if ((unsigned char)value <= 5) {
                            output[destIndex] = text[srcIndex];
                        } else if ((int)(unsigned char)value <= skillLevel + 10) {
                            output[destIndex] = text[srcIndex];
                        } else if ((unsigned char)value <= 0x62 || destIndex <= 0
                                   || (output + destIndex)[-1] == ' '
                                   || text[srcIndex + 1] == ' '
                                   || srcIndex == len - 1) {
                            if ((int)(unsigned char)value - skillLevel > 0x1e) {
                                output[destIndex] = (char)(RandNbr() % 0x1a) + 0x60;
                            } else {
                                if (isVowel(text[srcIndex]) != 0) {   // 0x00505a6c
                                    output[destIndex] = RandomVowel();   // 0x00505cd4
                                } else {
                                    do {
                                        output[destIndex] = (char)(RandNbr() % 0x19) + 0x61;
                                    } while (isVowel(output[destIndex]) != 0);   // 0x00505a6c
                                }
                            }
                        } else {
                            output[destIndex] = ' ';
                        }
                    }
                    destIndex++;
                    srcIndex++;
                    remaining--;
                } while (remaining != 0);
            }
            output[destIndex] = 0;
        } else {
            ((int)strcpy((char*)((int)output), (const char*)((int)text)));  // 0x005c63c0
        }
    }
}
