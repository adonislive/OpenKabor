#include <stdio.h>
#include <string.h>
#include <wchar.h>
#include "Comms.h"

// 0x1002f050 -- sends the server the end of any file it names, as much as it asks for; a text instead when the file can't be opened.
// Mistakes of the DLL: the size isn't checked against the 0x40000 bytes of sisaScratchBuffer; the server's texts are copied without looking at their
// length: firstText has 20 characters, name and text 128; and what doesn't fit into the message's 0x2000 bytes isn't sent at all (pack_string)
void __cdecl sendRequestedFile(void *message)
{
    wchar_t firstText[20];
    char name[128];
    wchar_t text[128];                  // goes back with the answer
    wchar_t error[0x400];

    unpack_begin(message);
    wcscpy(firstText, IncommingConvert(unpack_string()));
    strcpy(name, unpack_string());
    int size = unpack_long();
    wcscpy(text, IncommingConvert(unpack_string()));
    memset(sisaScratchBuffer, 0, 0x20000);   // 0x101eb590; 0x20000 is its length in characters, so only the first half is cleared

    FILE *file = fopen(name, "rb");
    if (file != 0 && file != (FILE *)-1) {   // fopen never returns -1, but the bytes have the test
        fseek(file, 0, SEEK_END);
        int length = ftell(file);
        fseek(file, 0, SEEK_SET);
        if (length > size)
            fseek(file, length - size, SEEK_SET);
        fread(sisaScratchBuffer, 1, size, file);   // 0x101eb590
        fclose(file);
    } else {
        _snwprintf(error, 0x400, eqText.strings[SISATEXT_TEXTFILE_ERROR], IncommingConvert(name));   // 0x1007ff60
        strcpy((char *)sisaScratchBuffer, OutgoingConvert(error));   // 0x101eb590
    }

    pack_begin(SISAMSG_SEND_FILE);
    pack_string(OutgoingConvert(firstText));
    pack_string(name);
    pack_string(OutgoingConvert(text));
    pack_string((char *)sisaScratchBuffer);   // 0x101eb590
    connection_send(sisa_server, pack_data, pack_offset, 1, 1);   // 0x1028ccbc, 0x1028cde0, 0x10292de4
}
