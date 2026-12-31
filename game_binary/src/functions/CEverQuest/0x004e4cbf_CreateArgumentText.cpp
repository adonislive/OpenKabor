// ============================================================================
// 0x004e4cbf CreateArgumentText
// PPC names it, CreateArgumentText(char*, unsigned long, argumentText*), in its slot between msg_guild_peace 0x004e4b09
// and msg_who_response 0x004e4d3d; ours was UnpackFormattedMsg. PPC's says what it makes: the client's argumentText.
// ============================================================================
// 0x004e4cbf — real C++ (byte-by-byte pointer walk, goto control flow, paramCount as loop var)
#include "Packets.h"   // formattedMsg, message 0x4241 / 0x4243
// messageData is formattedMsg (message 0x4241 / 0x4243, Packets.h); args is argumentText (Packets.h), the client's own form
// of it, not a message. The packed record's spawn id and string id (unaligned at +2) are copied a byte at a time, then the
// parameter pointers through paramPtr.
extern "C" int __cdecl CreateArgumentText(formattedMsg* messageData, unsigned long messageLength, argumentText* args)   // 0x004e4cbf
{
    char* src = (char*)messageData;   // the packed record, read a byte at a time
    char* dst;

    ((char*)&args->source)[0] = *src++;
    ((char*)&args->source)[1] = *src++;
    dst = (char*)&args->token;
    *dst++ = *src++;
    *dst++ = *src++;
    *dst++ = *src++;
    *dst++ = *src++;
    args->param[0] = src;

    int paramCount = 1;
    messageLength -= 6;
    unsigned int pos = 0;
    if (messageLength == 0)
        goto fill_rest;

    {
        char** paramPtr = &args->param[1];
        do {
            if (src[pos] == '\0' && pos < (unsigned int)(messageLength - 1)) {
                paramCount++;
                *paramPtr++ = &src[pos + 1];
            }
            pos++;
        } while (pos < (unsigned int)messageLength);
        if (paramCount >= 10)
            goto all_done;
    }

fill_rest:
    for (; paramCount < 10; paramCount++)
        args->param[paramCount] = 0;

all_done:
    return 0;
}
