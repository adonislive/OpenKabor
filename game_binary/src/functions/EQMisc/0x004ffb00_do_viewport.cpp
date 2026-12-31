#include <stdio.h>  // sprintf (the real C runtime header)
#include <string.h>  // strlen, strstr (the real C runtime header)
#include <stdlib.h>  // atoi (the real C runtime header)
// 0x004ffb00 /viewport
// __cdecl free function (unused_param, command_string)

extern "C" unsigned char g_0x008092d8;   // is_new_ui (byte)
#include "CEverQuest.h"

#include "EQMisc.h"
int __cdecl GetUIIniFilename();   // definer's C++ declaration; 0x00437481
void __cdecl SaveToUIIniFile(char* section, char* key, char* value);   // definer's C++ declaration; 0x004374fa



#include "CDisplay.h"


#include "StringTable.h"


class EQPlayer;   // Mac / PPC parameter type of do_viewport
// 0x004ffb00
void do_viewport(EQPlayer* unused_param, char* command_string)
{
    int viewport_width = -1;
    int viewport_height = -1;
    int viewport_x = -1;
    int viewport_y = -1;
    int rw;
    int rh;
    char width_token[64];
    char x_token[64];
    char y_token[64];
    char height_token[64];
    char ini_key_buffer[128];
    char value_buffer[16];

    if (g_bNewUI != 1)
        return;

    if (strlen(command_string) > 0) {  // 0x005c69d0
        if (strstr(command_string, "reset") != 0) {  // 0x005c7100; 0x0060d008
            viewport_width = 0;
            viewport_height = 0;
            rw = g_mouse_screen_res_x;
            rh = g_mouse_screen_res_y;
            viewport_x = rw;
            viewport_y = rh;
        } else {
            char* rem = g_pEverQuest->GrabFirstWord2(command_string, width_token, 0x40); // 0x00545b0f
            rem = g_pEverQuest->GrabFirstWord2(rem, height_token, 0x40); // 0x00545b0f
            rem = g_pEverQuest->GrabFirstWord2(rem, x_token, 0x40); // 0x00545b0f
            g_pEverQuest->GrabFirstWord2(rem, y_token, 0x40); // 0x00545b0f

            if (is_number((char*)(width_token)) != 0)
                viewport_width = atoi(width_token);  // 0x005c67f6
            if (is_number((char*)(height_token)) != 0)
                viewport_height = atoi(height_token);  // 0x005c67f6
            if (is_number((char*)(x_token)) != 0)
                viewport_x = atoi(x_token);  // 0x005c67f6
            if (is_number((char*)(y_token)) != 0)
                viewport_y = atoi(y_token);  // 0x005c67f6

            if (viewport_width <= -1 || viewport_height <= -1)
                goto print_label;
            rh = g_mouse_screen_res_y;
            rw = g_mouse_screen_res_x;
        }

        if (viewport_x > -1 && viewport_y > -1) {
            if (viewport_x > rw)
                viewport_x = rw;
            if (viewport_y > rh)
                viewport_y = rh;
            if (viewport_x + viewport_width > rw)
                viewport_width = rw - viewport_x;
            if (viewport_y + viewport_height > rh)
                viewport_height = rh - viewport_y;

            g_viewport_left = (short)viewport_width;
            g_viewport_right = (short)(viewport_x + viewport_width);
            g_viewport_top = (short)viewport_height;   // 0x0079854a
            g_viewport_bottom = (short)(viewport_y + viewport_height);   // 0x0079854e

            g_pDisplay->UpdateCameraAfterModeSwitch(); // 0x004acb64

            if (GetUIIniFilename() == 0)   // 0x00437481
                return;

            sprintf(ini_key_buffer, "ViewPort%dx%d", g_mouse_screen_res_x, g_mouse_screen_res_y);  // 0x005c5f6c; 0x0060db40

            sprintf(value_buffer, "%d", viewport_width);  // 0x005c5f6c; 0x005fb348
            SaveToUIIniFile(ini_key_buffer, "X", value_buffer);   // 0x004374fa; 0x0060db3c
            sprintf(value_buffer, "%d", viewport_height);  // 0x005c5f6c; 0x005fb348
            SaveToUIIniFile(ini_key_buffer, "Y", value_buffer);   // 0x004374fa; 0x005fe850
            sprintf(value_buffer, "%d", viewport_x);  // 0x005c5f6c; 0x005fb348
            SaveToUIIniFile(ini_key_buffer, "W", value_buffer);   // 0x004374fa; 0x005fe84c
            sprintf(value_buffer, "%d", viewport_y);  // 0x005c5f6c; 0x005fb348
            SaveToUIIniFile(ini_key_buffer, "H", value_buffer);   // 0x004374fa; 0x0060db38
            return;
        }
    }

print_label:
    sprintf(ini_key_buffer, "x=%d y=%d w=%d h=%d", (int)g_viewport_left, (int)g_viewport_top, (int)g_viewport_right - (int)g_viewport_left, (int)g_viewport_bottom - (int)g_viewport_top);   // 0x005c5f6c; 0x0060db24
    g_pEverQuest->dsp_chat(ini_key_buffer, 0x111, 1); // 0x00537f99
    g_pEverQuest->dsp_chat( // 0x00537f99
        g_pStringTable->getString(STR_USAGE_VIEWPORT_X_Y_WIDTH_HEIGHT, 0), 0x111, 1); // 0x007f9490; 0x00550efe
}
