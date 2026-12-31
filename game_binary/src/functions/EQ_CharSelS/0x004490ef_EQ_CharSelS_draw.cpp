#include <string.h>  // strcpy, strlen, strcmp (the real C runtime header)
#include "EQMisc.h"   // g_FontArial12, g_FontArial20
extern int g_0x0063d3ac; // FontArial12
extern int g_0x0063d3bc; // FontArial20
extern int g_0x0079546c; // EQ_Image*
extern int g_0x00795470; // EQ_Image*
extern int g_0x00795474; // EQ_Image*
extern int g_0x00795478; // EQ_Image*
extern int g_0x00795480; // EQ_Image*
extern int g_0x00795484; // EQ_Image*
extern int g_0x00795488; // EQ_Image*
extern int g_0x0079831c; // ZoneUnavailable
extern int g_0x007d01e0; // chatColorScheme
#include "EQ_Image.h"   // EQ_Image::draw 0x0044fc9b
// 0x004490ef EQ_CharSelS_draw (monster, 297 instrs)

#include "EQ_TextO.h"
#include "CDisplay.h"
#include "EQWorldData.h"
typedef long LONG;
#include "EQ_Overlay.h"
struct tagRECT { LONG left; LONG top; LONG right; LONG bottom; };

extern "C" int g_0x007957dc;   // EQ_Image*
extern "C" int g_0x007959b0;   // EQ_Image*
#include "CEverQuest.h"
extern "C" int g_0x00809458;   // FontArial20 glyph widths base
extern "C" int g_0x005e76dc;   // float pool: 5000.0f

int __cdecl fdebug(const char* fmt, ...);   // definer's C++ declaration; 0x00564b10


#include "StringTable.h"





#pragma optimize("y", off)
#include "EQ_CharSelS.h"
void EQ_CharSelS::draw()   // 0x004490ef
{
    char name[256];
    int len;
    int i;

    if (IsActive() == 0) // 0x0049cdab
        return;

    g_pDisplay->SetYon(*(float*)&g_0x005e76dc); // 0x004aca7f
    EQ_Overlay::draw(1); // 0x0046a0cc

    if (g_0x007d01e0 != 0) {
        int* r158 = ButtonRects[11];
        if (PressedButton == 0xb)
            ((EQ_Image*)g_0x007957dc)->draw((tagRECT*)(r158), 1);
        else
            ((EQ_Image*)g_0x007959b0)->draw((tagRECT*)(r158), 1);

        g_pTextO->WriteTextHD( // 0x0049bf8c
            g_pStringTable->getString(STR_MONSTER_CHARSELECT, 0), // 0x007f9490; 0x00550efe
            ButtonRects[11][0] + 7, ButtonRects[11][1] + 3, 0x14, g_FontArial12, 1);   // 0x0063d3ac
    }

    int charIndex = 0;
    do {
        if (strcmp(g_pEverQuest->CharNames[charIndex], "<none>") == 0) {  // 0x005c6940; 0x005fc560
            if (PressedButton == charIndex)
                ((EQ_Image*)g_0x00795478)->draw((tagRECT*)ButtonRects[charIndex], 1);
            else
                ((EQ_Image*)g_0x00795474)->draw((tagRECT*)ButtonRects[charIndex], 1);
        } else if (SelectedCharacter == charIndex) {
            ((EQ_Image*)g_0x00795470)->draw((tagRECT*)ButtonRects[charIndex], 1);
            strcpy(name, g_pEverQuest->CharNames[charIndex]);  // 0x005c63c0
            len = strlen(name);  // 0x005c69d0
            int acc = 0;
            i = 0;
            if (0 < len) {
                do {
                    if (name[i] < 0 || name[i] > 0x7f)
                        fdebug("ERROR: character in string would exceed the boundaries %s, %c, %d\n", name, name[i], name[i]);   // 0x00564b10; 0x005feba4
                    else
                        acc += *(int*)(g_0x00809458 + name[i] * 4);
                    i++;
                } while (i < len);
            }
            g_pTextO->WriteTextHD(name, (short)(0xb1 - acc / 2), // 0x0049bf8c
                                                   ButtonRects[charIndex][1] + 10, 0, g_FontArial20, 1);   // 0x0063d3bc
        } else {
            ((EQ_Image*)g_0x0079546c)->draw((tagRECT*)ButtonRects[charIndex], 1);
            strcpy(name, g_pEverQuest->CharNames[charIndex]);  // 0x005c63c0
            len = strlen(name);  // 0x005c69d0
            int acc = 0;
            i = 0;
            if (0 < len) {
                do {
                    if (0 < name[i])
                        acc += *(int*)(g_0x00809458 + name[i] * 4);
                    i++;
                } while (i < len);
            }
            g_pTextO->WriteTextHD(name, (short)(0xb1 - acc / 2), // 0x0049bf8c
                                                   ButtonRects[charIndex][1] + 10, 0, g_FontArial20, 1);   // 0x0063d3bc
        }
        charIndex++;
    } while (charIndex < 8);

    if (g_0x0079831c != 0) {
        g_pTextO->WriteTextHD( // 0x0049bf8c
            g_pStringTable->getString(STR_THAT_ZONE_IS_UNAVAILABLE, 0), // 0x007f9490; 0x00550efe
            0x18b, 0x1b9, 0xa, g_FontArial20, 1);   // 0x0063d3bc
    } else {
        EQ_CharSelS* kb = g_pCharSelS;
        if (kb->EnterWorldRequested != 0 && kb->PressedButton == -1 && kb->SelectedCharacter != -1) {
            if (kb->CountAvailableCharacters() <= 0) // 0x00448b0f
                goto after_text;
            int exp = g_pEQWorldData->ExpansionZone( // 0x00523ec1
                g_pEverQuest->CharZoneIds[SelectedCharacter]);
            if (exp == 3)
                g_pTextO->WriteTextHD( // 0x0049bf8c
                    g_pStringTable->getString(STR_ENTERING_LUCLIN, 0), // 0x007f9490; 0x00550efe
                    0x1a9, 0x1b9, 0xa, g_FontArial20, 1);   // 0x0063d3bc
            else
                g_pTextO->WriteTextHD( // 0x0049bf8c
                    g_pStringTable->getString(STR_ENTERING_NORRATH, 0), // 0x007f9490; 0x00550efe
                    0x1a9, 0x1b9, 0xa, g_FontArial20, 1);   // 0x0063d3bc
        } else {
            if (SelectedCharacter == -1)
                goto after_text;
            g_pEQWorldData->GetFullZoneName( // 0x00523e49
                g_pEverQuest->CharZoneIds[SelectedCharacter], name);
            len = strlen(name);  // 0x005c69d0
            int acc = 0;
            i = 0;
            if (0 < len) {
                do {
                    if (0 < name[i])
                        acc += *(int*)(g_0x00809458 + name[i] * 4);
                    i++;
                } while (i < len);
            }
            g_pTextO->WriteTextHD(name, (short)(0x1e9 - acc / 2), // 0x0049bf8c
                                                   0x1b9, 0xa, g_FontArial20, 1);   // 0x0063d3bc
        }
    }

after_text:
    {
        short button = PressedButton;
        if (button != -1) {
            switch (button) {
            case 8:
                ((EQ_Image*)g_0x00795480)->draw((tagRECT*)ButtonRects[8], 1);
                break;
            case 9:
                ((EQ_Image*)g_0x00795484)->draw((tagRECT*)ButtonRects[9], 1);
                break;
            case 10:
                ((EQ_Image*)g_0x00795488)->draw((tagRECT*)ButtonRects[10], 1);
                break;
            }
        }
    }
}
#pragma optimize("", on)
