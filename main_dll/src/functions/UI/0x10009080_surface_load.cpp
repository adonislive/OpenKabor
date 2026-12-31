#include <stdlib.h>
#include <string.h>
#include "Surface.h"
#include "Errors.h"
#include "Utf8.h"
#include "ConfigFile.h"
#include "Language.h"
#include "PackFile.h"
#include "FilePath.h"
#include "PackFS.h"     // only for the number of declarations, see below

// the body of 0x10009fc0, here because the DLL expands it in three of the calls below
inline SharedString::SharedString(const char *path)
    : m_pfs(0)
{
    tag = 0;
    unsigned int length;
    if (!path || (length = strlen(path)) == 0)
        return;
    m_pfs = SharedArray<char>(length + 1);
    strcpy(&m_pfs[0], path);
    tag = 0;
}

// 0x10009080 surface_load (the DLL's own name, from its error text) -- reads a 24-bit bitmap from the art packs, the language's own two first. When it
// isn't there, the prefix (fr_ and so on) comes off the name and the packs eqfeart10 down to eqfeart1 are asked. On the way it also opens the packs of
// the languages further down the switch, but takes nothing from them. Returns 0 when none has it
UISurface * __cdecl surface_load(const wchar_t *name, int bitsPerPixel)
{
    // The order of these decides which stack slots surface, bits and pitch get. So does the number of declarations before the function,
    // modulo 64: there may be one more or one fewer than now. If it fails, another #include can put it right, as PackFS.h does.
    UISurface *surface = 0;
    unsigned char *bits = 0;
    int pitch = 0;
    unsigned char *row = 0;
    int y = 0;
    int x = 0;
    BITMAPFILEHEADER header;

    if (name == 0) {
        showErrorMessageAndExit(eqText.strings[ERROR_NO_FILENAME]);   // 0x1007ff60
        return 0;
    }
    PackFile *file = new PackFile;
    int language = getConfigFileReader(true, "eqfecfg.cfg")->language;
    // the ifs below stay nested: joined with && they compile to other code
    switch (language) {
    case LANGUAGE_KOREAN:
        if (!file->open("eqfeart_korean2.pak", OutgoingConvert(name)))
            if (!file->open("eqfeart_korean.pak", OutgoingConvert(name)))
                language = LANGUAGE_ENGLISH;
        if (language != LANGUAGE_ENGLISH)
            break;
        if (wcsnicmp(name, L"ko_", 3) == 0)
            name += 3;
    case LANGUAGE_JAPANESE:
        if (!file->open("eqfeart_japanese2.pak", OutgoingConvert(name)))
            if (!file->open("eqfeart_japanese.pak", OutgoingConvert(name)))
                language = LANGUAGE_ENGLISH;
        if (language != LANGUAGE_ENGLISH)
            break;
        if (wcsnicmp(name, L"ja_", 3) == 0)
            name += 3;
    case LANGUAGE_FRENCH:
        if (!file->open("eqfeart_french2.pak", OutgoingConvert(name)))
            if (!file->open("eqfeart_french.pak", OutgoingConvert(name)))
                language = LANGUAGE_ENGLISH;
        if (language != LANGUAGE_ENGLISH)
            break;
        if (wcsnicmp(name, L"fr_", 3) == 0)
            name += 3;
    case LANGUAGE_GERMAN:
        if (!file->open("eqfeart_german2.pak", OutgoingConvert(name)))
            if (!file->open("eqfeart_german.pak", OutgoingConvert(name)))
                language = LANGUAGE_ENGLISH;
        if (language != LANGUAGE_ENGLISH)
            break;
        if (wcsnicmp(name, L"de_", 3) == 0)
            name += 3;
    case LANGUAGE_ENGLISH:
        if (!file->open("eqfeart10.pak", OutgoingConvert(name)))
            if (!file->open("eqfeart9.pak", OutgoingConvert(name)))
                if (!file->open("eqfeart8.pak", OutgoingConvert(name)))
                    if (!file->open("eqfeart7.pak", OutgoingConvert(name)))
                        if (!file->open("eqfeart6.pak", OutgoingConvert(name)))
                            if (!file->open("eqfeart5.pak", OutgoingConvert(name)))
                                if (!file->open("eqfeart4.pak", OutgoingConvert(name)))
                                    if (!file->open("eqfeart3.pak", OutgoingConvert(name)))
                                        if (!file->open("eqfeart2.pak", OutgoingConvert(name)))
                                            if (!file->open("eqfeart1.pak", OutgoingConvert(name))) {
                                                delete file;
                                                return 0;
                                            }
    }

    file->read((char *)&header, sizeof(header));
    int size = header.bfOffBits - sizeof(header);
    BITMAPINFOHEADER *info = (BITMAPINFOHEADER *)malloc(size);
    file->read((char *)info, size);
    if (info->biBitCount != 24) {
        delete file;
        free(info);
        showErrorMessageAndExit(eqText.strings[ERROR_BPM_NOT_24], name);   // 0x1007ff60
        return 0;
    }
    pitch = ((info->biWidth * info->biBitCount + 31) >> 3) & ~3;
    int length = info->biHeight * pitch;
    bits = (unsigned char *)malloc(length);
    file->read((char *)bits, length);
    surface = surface_create(info->biWidth, info->biHeight, bitsPerPixel);
    if (surface != 0) {
        surface_lock(surface);
        if (bitsPerPixel == 16) {
            row = (unsigned char *)surface->pixels;
            for (y = 0; y < info->biHeight; y++) {
                int from = (info->biHeight - y - 1) * pitch;
                for (x = 0; x < info->biWidth; x++) {
                    unsigned char blue = bits[from++] >> colorFormat.loss.rgbBlue;   // 0x1005e1a0
                    unsigned char green = bits[from++] >> colorFormat.loss.rgbGreen;   // 0x1005e1a0
                    unsigned char red = bits[from++] >> colorFormat.loss.rgbRed;   // 0x1005e1a0
                    ((unsigned short *)row)[x] = (red << colorFormat.shift.rgbRed) | (green << colorFormat.shift.rgbGreen) |   // 0x1005e1a0
                                                 (blue << colorFormat.shift.rgbBlue);   // 0x1005e1a0
                }
                row += surface->pitch;
            }
        }
        surface_unlock(surface);
    }
    free(bits);
    free(info);
    file->close();
    delete file;
    return surface;
}
