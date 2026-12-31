// 0x0056f5a0 CSidlScreenWnd_LoadIniInfo
// member function, this=ESI, no EBP frame (/O1 = /Os)
#pragma optimize("t", on)

int __cdecl GetUIIniFilename();   // definer's C++ declaration; 0x00437481
void __cdecl GetEQScreenRes(int* widthPtr, int* heightPtr);   // definer's C++ declaration; 0x004375bd
extern "C" int __cdecl sprintf(char *, const char *, ...);  // 0x005c5f6c _sprintf (the library_names.h prototype)
extern "C" int __cdecl sscanf(const char *, const char *, ...);  // 0x005c6729 _sscanf (the library_names.h prototype)
extern "C" void __cdecl LoadStringFromUIIniFile(char*, const char*, char*, char*, int); // 0x00437542; LoadStringFromUIIniFile
extern "C" int __cdecl LoadIntFromUIIniFile(const char*, const char*, int);          // 0x0043756d; LoadIntFromUIIniFile

extern "C" char g_0x0062a78c;   // g_UseIniFile (EQMisc.h), kept by address on purpose: including EQMisc.h changes this file's code (measured, as in the prep's include experiment); m_useIniFile
extern "C" char g_0x005fc66c[];   // "%s"
extern "C" char strings_False[];   // "FALSE"; 0x005fb6e8

// Left on purpose (measured): nothing in this file names CXRect_li, but deleting it changes this function's code.
struct CXRect_li { int left, top, right, bottom; };

#include "CSidlScreenWnd.h"

void CSidlScreenWnd::LoadIniInfo()   // 0x0056f5a0
{
    char iniValue[256];
    char defaultValue[256];
    char key[256];

    int screenWidth, screenHeight;
    int visibleValue = 0;
    int iniTop = Location.top;
    int iniLeft = Location.left;
    int iniWidth = Location.right - iniLeft;
    int iniHeight = Location.bottom - iniTop;

    if (ParentWnd == 0 && GetUIIniFilename()) {   // 0x00437481
        GetEQScreenRes(&screenWidth, &screenHeight);   // 0x004375bd

        if (((int)EnableINIStorage) & 1) {
            // XPos
            sprintf(key, "XPos%dx%d", IniResolutionX, IniResolutionY);  // 0x005c5f6c; 0x0062a848
            sprintf(defaultValue, "%d", iniLeft);  // 0x005c5f6c; 0x005fb348
            if (g_0x0062a78c) {
                LoadStringFromUIIniFile(INIStorageName.operator char*(), key, defaultValue, iniValue, 256);   // 0x00437542
                sscanf(iniValue, "%d", &iniLeft);  // 0x005c6729; 0x005fb348
            }
            iniLeft = ConvertToRes(iniLeft, iniWidth, IniResolutionX, screenWidth);
            sprintf(defaultValue, "%d", iniLeft);  // 0x005c5f6c; 0x005fb348
            sprintf(key, "XPos%dx%d", screenWidth, screenHeight);  // 0x005c5f6c; 0x0062a848
            if (g_0x0062a78c) {
                LoadStringFromUIIniFile(INIStorageName.operator char*(), key, defaultValue, iniValue, 256);   // 0x00437542
                sscanf(iniValue, "%d", &iniLeft);  // 0x005c6729; 0x005fb348
            }
            if (screenWidth - iniLeft < 4)
                iniLeft = screenWidth - 4;
            Location.left = iniLeft;
            Location.right = iniWidth + iniLeft;

            // YPos
            sprintf(key, "YPos%dx%d", IniResolutionX, IniResolutionY);  // 0x005c5f6c; 0x0062a83c
            sprintf(defaultValue, "%d", iniTop);  // 0x005c5f6c; 0x005fb348
            if (g_0x0062a78c) {
                LoadStringFromUIIniFile(INIStorageName.operator char*(), key, defaultValue, iniValue, 256);   // 0x00437542
                sscanf(iniValue, "%d", &iniTop);  // 0x005c6729; 0x005fb348
            }
            iniTop = ConvertToRes(iniTop, iniHeight, IniResolutionY, screenHeight);
            sprintf(defaultValue, "%d", iniTop);  // 0x005c5f6c; 0x005fb348
            sprintf(key, "YPos%dx%d", screenWidth, screenHeight);  // 0x005c5f6c; 0x0062a83c
            if (g_0x0062a78c) {
                LoadStringFromUIIniFile(INIStorageName.operator char*(), key, defaultValue, iniValue, 256);   // 0x00437542
                sscanf(iniValue, "%d", &iniTop);  // 0x005c6729; 0x005fb348
            }
            if (screenHeight - iniTop < 4)
                iniTop = screenHeight - 4;
            Location.bottom = iniHeight + iniTop;
            IniResolutionX = screenWidth;
            Location.top = iniTop;
            IniResolutionY = screenHeight;
        }

        if (!g_0x0062a78c) {
            int r_ = iniWidth + iniLeft; int b_ = iniHeight + iniTop;   // both sums first, then the stores (the order the original's +0x330 keeps with DrawChildItem's declared parameters in CXWnd.h)
            Location.right = r_; Location.bottom = b_;
        } else {
            if (((int)EnableINIStorage) & 0x100) {
                sprintf(defaultValue, "%d", 1);  // 0x005c5f6c; 0x005fb348
                LoadStringFromUIIniFile(INIStorageName.operator char*(), "Show", defaultValue, iniValue, 256);  // 0x00437542; 0x0062a834
                sscanf(iniValue, "%d", &visibleValue);  // 0x005c6729; 0x005fb348
                IniVisible = (visibleValue == 1);
            }
            if (((int)EnableINIStorage) & 2) {
                sprintf(defaultValue, "%d", iniWidth);  // 0x005c5f6c; 0x005fb348
                LoadStringFromUIIniFile(INIStorageName.operator char*(), "Width", defaultValue, iniValue, 256);   // 0x00437542; 0x005fea4c
                sscanf(iniValue, "%d", &iniWidth);  // 0x005c6729; 0x005fb348
                if (iniWidth > screenWidth)
                    iniWidth = screenWidth;
                Location.right = iniWidth + iniLeft;
                sprintf(defaultValue, "%d", iniHeight);  // 0x005c5f6c; 0x005fb348
                LoadStringFromUIIniFile(INIStorageName.operator char*(), "Height", defaultValue, iniValue, 256);  // 0x00437542; 0x005fea44
                sscanf(iniValue, "%d", &iniHeight);  // 0x005c6729; 0x005fb348
                if (iniHeight > screenHeight)
                    iniHeight = screenHeight;
                Location.bottom = iniHeight + iniTop;
            }
            if (((int)EnableINIStorage) & 0x10) {
                unsigned int c6c = (unsigned int)((int)BGTint);
                unsigned char r = (unsigned char)(c6c >> 0x10);
                unsigned char g = (unsigned char)(c6c >> 8);
                unsigned char b = (unsigned char)((int)BGTint);
                sprintf(defaultValue, "%d", r);  // 0x005c5f6c; 0x005fb348
                LoadStringFromUIIniFile(INIStorageName.operator char*(), "BGTint.red", defaultValue, iniValue, 256);   // 0x00437542; 0x0062a828
                sscanf(iniValue, "%d", &r);  // 0x005c6729; 0x005fb348
                sprintf(defaultValue, "%d", g);  // 0x005c5f6c; 0x005fb348
                LoadStringFromUIIniFile(INIStorageName.operator char*(), "BGTint.green", defaultValue, iniValue, 256);  // 0x00437542; 0x0062a818
                sscanf(iniValue, "%d", &g);  // 0x005c6729; 0x005fb348
                sprintf(defaultValue, "%d", b);  // 0x005c5f6c; 0x005fb348
                LoadStringFromUIIniFile(INIStorageName.operator char*(), "BGTint.blue", defaultValue, iniValue, 256);  // 0x00437542; 0x0062a80c
                sscanf(iniValue, "%d", &b);  // 0x005c6729; 0x005fb348
                BGTint = (((r | 0xffffff00) << 8 | g) << 8) | b;
            }
            if (((int)EnableINIStorage) & 8) {
                sprintf(defaultValue, g_0x005fc66c, Fades ? "true" : strings_False);  // 0x005c5f6c; 0x005fb6d0; 0x005fb6e8
                LoadStringFromUIIniFile(INIStorageName.operator char*(), "Fades", defaultValue, iniValue, 256);  // 0x00437542; 0x0062a804
                char fades = (iniValue[0] == 't' || iniValue[0] == 'T' || iniValue[0] == '1');
                Fades = fades;
                int fadeDelay = ((int)FadeDelay);
                FadeDelay = LoadIntFromUIIniFile(INIStorageName.operator char*(), "Delay", fadeDelay);  // 0x0043756d; 0x005fdca0
                int fadeDuration = ((int)FadeDuration);
                int t0c = LoadIntFromUIIniFile(INIStorageName.operator char*(), "Duration", fadeDuration);  // 0x0043756d; 0x005fdca8
                unsigned char tmp;
                tmp = UnfadedAlpha;
                FadeDuration = t0c;
                sprintf(defaultValue, "%d", tmp);  // 0x005c5f6c; 0x005fb348
                LoadStringFromUIIniFile(INIStorageName.operator char*(), "Alpha", defaultValue, iniValue, 256);  // 0x00437542; 0x005fdcb4
                sscanf(iniValue, "%d", &tmp);  // 0x005c6729; 0x005fb348
                UnfadedAlpha = tmp;
                tmp = FadedAlpha;
                sprintf(defaultValue, "%d", tmp);  // 0x005c5f6c; 0x005fb348
                LoadStringFromUIIniFile(INIStorageName.operator char*(), "FadeToAlpha", defaultValue, iniValue, 256);  // 0x00437542; 0x005fdcbc
                sscanf(iniValue, "%d", &tmp);  // 0x005c6729; 0x005fb348
                FadedAlpha = tmp;
            }
            sprintf(defaultValue, g_0x005fc66c, ((char)IsLocked) ? "true" : strings_False);  // 0x005c5f6c; 0x005fb6d0; 0x005fb6e8
            LoadStringFromUIIniFile(INIStorageName.operator char*(), "Locked", defaultValue, iniValue, 256);  // 0x00437542; 0x0062a7fc
            char cf = iniValue[0];
            bool vf = (cf == 't' || cf == 'T' || cf == '1');
            if (((char)LockEnable))
                IsLocked = vf;
        }

        MoveAndInvalidate(*(CXRect*)&Location);   // 0x00573600
    }
}
