#include <wchar.h>
#include "ConfigFile.h"
#include "Comms.h"
#include "Language.h"

// 0x1002df80 -- sends a line of the chat. When the language isn't English the text goes twice: with that language, and as English
void __cdecl sendChatMessage(const wchar_t *text)
{
    if (wcslen(text) != 0) {
        // the bytes need both messages written out in full
        if (getConfigFileReader(true, "eqfecfg.cfg")->language != LANGUAGE_ENGLISH) {
            pack_begin(SISAMSG_CHAT);
            pack_byte(getConfigFileReader(true, "eqfecfg.cfg")->language);
            pack_string(OutgoingConvert(text));
            pack_byte(LANGUAGE_ENGLISH);
            pack_string(OutgoingConvert(text));
            connection_send(sisa_server, pack_data, pack_offset, 1, 1);   // 0x1028ccbc, 0x1028cde0, 0x10292de4
        } else {
            pack_begin(SISAMSG_CHAT);
            pack_byte(LANGUAGE_ENGLISH);
            pack_string(OutgoingConvert(text));
            connection_send(sisa_server, pack_data, pack_offset, 1, 1);   // 0x1028ccbc, 0x1028cde0, 0x10292de4
        }
    }
}
