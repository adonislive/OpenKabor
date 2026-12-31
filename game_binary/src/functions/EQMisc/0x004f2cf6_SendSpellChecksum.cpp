#include <sys/types.h>  // for <sys/stat.h>
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include <sys/stat.h>  // _stat (the real C runtime header)
#include <stdio.h>  // fclose, fopen, fread, sprintf (the real C runtime header)
extern "C" int g_0x00799770;  // best guess: languageId
// 0x004f2cf6 SendSpellChecksum
//
// a redundant test on a value, nested inside a textually IDENTICAL
// enclosing test, is branch-threaded away by c2 (zero bytes emitted) but still
// counts as a REFERENCE during register weighting -- it bought upperBound the
// third reference it needed to outrank the whole-function buffer for EDI
// (buffer->EBX, prologue 53 56, shrink-wrapped push edi).
// a use of a value inside that threaded-away arm survives front-end
// copy propagation, so `sampleCount` stays a 2-use variable and the `- 1` cannot
// fold into the EAX chain as `dec eax; mov edi,eax` -- c2 emits the original's
// 3-address `lea edi,[eax-1]` instead. Zero bytes for either reference.

extern "C" {



    void __cdecl send_message(void* world, int op, void* data, int sz, int last);   // 0x0054e51a
}
#include "EQMisc.h"
int __cdecl fdebug(const char* fmt, ...);   // definer's C++ declaration; 0x00564b10
unsigned int __cdecl crc32mem(char* buffer, long length);   // definer's C++ declaration; 0x0054ce78

extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)
extern "C" __declspec(dllimport) void* __stdcall GlobalAlloc(int, int); // 0x005e3150 GlobalAlloc
extern "C" __declspec(dllimport) void* __stdcall GlobalFree(void*); // 0x005e3158 GlobalFree


#include "Packets.h"   // sp_chksum
extern "C" char strings_ERRORCouldnTOpenDestFile[];   // 0x0060c7b8 (the block; uses below at offsets into it)

extern "C" int __cdecl SendSpellChecksum()   // 0x004f2cf6
{
    int  remainingSamples;
    int  fileInfo[9];
    char spellFilePath[256];
    sp_chksum packet;

    sprintf(spellFilePath, strings_ERRORCouldnTOpenDestFile + 164,  // 0x005c5f6c; 0x0060c85c
                  g_Locales[g_LocaleIndex]);
    if (_stat(spellFilePath, (struct _stat *)(fileInfo)) != 0)  // 0x005c99a7
        return 0;

    char* spellDataBuffer = (char*)GlobalAlloc(0x40, fileInfo[5]); // 0x005e3150
    int fp = ((int)fopen(spellFilePath, "rb"));  // 0x005c7486; 0x005fd168
    int returnCode;
    if (fp == 0) {
        returnCode = 0;
        goto cleanup;
    }
    if (((int)fread(spellDataBuffer, (size_t)(fileInfo[5]), (size_t)(1), (FILE *)(fp))) != 1) {  // 0x005c733e
        fclose((FILE *)(fp));  // 0x005c72c1
        returnCode = 0;
        goto cleanup;
    }
    fclose((FILE *)(fp));  // 0x005c72c1
    {
        unsigned int checksumValue = crc32mem(spellDataBuffer, fileInfo[5]);   // 0x0054ce78
        fdebug(strings_ERRORCouldnTOpenDestFile + 144, checksumValue);   // 0x00564b10; 0x0060c848
        packet.cksum = checksumValue;
        packet.size = (unsigned int)fileInfo[5];
        if ((int)fileInfo[5] < 0x400)
            return 0;
        int sampleCount = (int)((unsigned int)fileInfo[5] >> 2);
        int upperBound = sampleCount - 1;
        int i = 0;
        remainingSamples = 0x100;
        do {
            int idx;
            if (upperBound <= 0) {
                idx = 0;
            } else {
                idx = RandNbr();
                if (upperBound > 0) {
                    idx = idx % (upperBound + 1);
                } else {
                    idx = idx % sampleCount;
                }
            }
            packet.wordnum[i] = idx;
            packet.wordval[i] = *(unsigned long*)(spellDataBuffer + idx * 4);
            i++;
            --remainingSamples;
        } while (remainingSamples != 0);
        send_message(&g_world, OP_ChecksumSpell, &packet, sizeof(packet), 1);   // 0x0054e51a
        returnCode = 1;
    }
cleanup:
    GlobalFree(spellDataBuffer); // 0x005e3158
    return returnCode;
}
