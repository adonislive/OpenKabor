#include "CLoadskinWnd.h"

extern "C" unsigned char g_0x008092d8;  // is_new_ui (byte)

void __cdecl SaveToUIIniFile(char* section, char* key, char* value);   // definer's C++ declaration; 0x004374fa

#include "CEverQuest.h"

#include "StringTable.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8


void __cdecl do_loadskin(EQPlayer* unused_param, char* command_string)   // 0x004f8655
{
    int zero = 0;
    char second_argument[128];
    char skin_name[128];
    char formatted_message[1024];

    if (g_bNewUI != zero) {
        if ((int)command_string == zero || *command_string == zero) {
            CLoadskinWnd* wnd = g_pLoadskinWnd;   // 0x0063d60c
            if ((int)wnd != zero) {
                wnd->Activate(); // 0x0042600d
            }
        } else {
            char* remaining = g_pEverQuest->GrabFirstWord(command_string, skin_name); // 0x00545aae
            g_pEverQuest->GrabFirstWord(remaining, second_argument); // 0x00545aae
            if (skin_name[0] == zero) {
                char* error = g_pStringTable->getString(STR_USAGE_LOADSKIN_SKINDIR_1_WHERE_SKINDIR, (bool*)(zero)); // 0x007f9490; 0x00550efe
                g_pEverQuest->dsp_chat(error); // 0x005380fd
            } else {
                SaveToUIIniFile("Main", "UISkin", skin_name);   // 0x004374fa; 0x006044c0; 0x006044d0
                build_token_string_PARAM((char*)(formatted_message), (int)(STR_READING_UI_DATA_FROM_UIFILES_DIRECTORY), (char*)(skin_name), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero));
                g_pEverQuest->dsp_chat(formatted_message); // 0x005380fd
                g_bReloadNewUI = 1;   // 0x008092d9
                if (second_argument[0] == 't' || second_argument[0] == 'T' || second_argument[0] == '1') {
                    g_bReloadWithINI = 1;   // 0x008092da
                } else {
                    g_bReloadWithINI = zero;   // 0x008092da
                }
            }
        }
    }
}
