#include <wchar.h>
#include "Comms.h"

// 0x1002dd70 SisaChatText (the Mac client's name) -- adds a line to the chat, in the colors for its kind (CHATTEXT_...); a name in front of a colon
// gets another color than the text. Shortens the caller's text to that name. No caller uses the kinds 1 and 7. Mistake of the DLL: it leaves out the
// character after the colon, the space, so a text that ends with its colon is read past the end
void __cdecl SisaChatText(wchar_t *text, int language, unsigned short kind)
{
    wchar_t *colon;

    switch (kind) {
    case CHATTEXT_SYSTEM:
        wcscpy(sisaScratchBuffer, L"<o>");   // 0x101eb590
        wcscat(sisaScratchBuffer, text);   // 0x101eb590
        break;
    case CHATTEXT_ROOM:
        colon = wcschr(text, L':');
        if (colon != 0) {
            if (colon == text) {
                wcscpy(sisaScratchBuffer, L"<g>");   // 0x101eb590
                wcscat(sisaScratchBuffer, colon + 1);   // 0x101eb590
            } else {
                wcscpy(sisaScratchBuffer, L"<b>");   // 0x101eb590
                colon[1] = 0;
                wcscat(sisaScratchBuffer, text);   // 0x101eb590
                wcscat(sisaScratchBuffer, L"<k>");   // 0x101eb590
                wcscat(sisaScratchBuffer, colon + 2);   // 0x101eb590
            }
        } else {
            wcscpy(sisaScratchBuffer, text);   // 0x101eb590
        }
        break;
    case CHATTEXT_PRIVATE:
        colon = wcschr(text, L':');
        if (colon != 0) {
            wcscpy(sisaScratchBuffer, L"<r>");   // 0x101eb590
            colon[1] = 0;
            wcscat(sisaScratchBuffer, text);   // 0x101eb590
            wcscat(sisaScratchBuffer, L"<k>");   // 0x101eb590
            wcscat(sisaScratchBuffer, colon + 2);   // 0x101eb590
        } else {
            wcscpy(sisaScratchBuffer, text);   // 0x101eb590
        }
        break;
    case CHATTEXT_NOTE:
        wcscpy(sisaScratchBuffer, L"<b>");   // 0x101eb590
        wcscat(sisaScratchBuffer, text);   // 0x101eb590
        break;
    case 7:
        wcscpy(sisaScratchBuffer, L"<x>");   // 0x101eb590
        wcscat(sisaScratchBuffer, text);   // 0x101eb590
        break;
    case 1:
        colon = wcschr(text, L':');
        if (colon != 0) {
            wcscpy(sisaScratchBuffer, L"<y>");   // 0x101eb590
            colon[1] = 0;
            wcscat(sisaScratchBuffer, text);   // 0x101eb590
            wcscat(sisaScratchBuffer, L"<x>");   // 0x101eb590
            wcscat(sisaScratchBuffer, colon + 2);   // 0x101eb590
        } else {
            wcscpy(sisaScratchBuffer, text);   // 0x101eb590
        }
        break;
    }
    showChatMessage(sisaScratchBuffer, language, kind);   // 0x101eb590
}
