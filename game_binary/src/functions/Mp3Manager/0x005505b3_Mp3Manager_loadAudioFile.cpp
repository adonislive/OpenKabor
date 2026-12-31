#include <io.h>  // _access (the real C runtime header)
#include <string.h>  // _stricmp, strchr, strrchr, _strnicmp, strcpy, strlen (the real C runtime header)
#include <stdlib.h>  // atoi (the real C runtime header)
#include <stdio.h>  // fclose, fgets, fopen, sprintf (the real C runtime header)
// 0x005505b3 Mp3Manager::loadAudioFile (ours; MMOBUGS InternalAdd, a note)
// Adds one .mp3 / .wav file as a playlist entry, or reads an .m3u list and adds each file it names (recursively, with
// the #EXTINF: seconds and name for the next file); returns how many entries it added. this=ESI, /Os base.
// SEH frame from new AudioPlayer(...) + ctor (operator delete on throw).
// Member function, ECX=this, RET 0xc cleans 3 stack args. EBX = zero cache.
// filename param slot [EBP+8] is re-read each use AND reused for `nextSeconds`.
// SINGLE `return count` join at the tail (mov eax,[ebp-0x10]) -- every
// count path gotos it; makePlayer falls into it. That shared join is what
// (a) forces count=1 to a MEMORY store and (b) occupies the pre-epilogue
// slot so the early `return 0` block cannot sink (stays inline, short jz).

extern "C" {
    extern char g_0x0060449c;                  // "%s%s"
}

#include "AudioPlayer.h"
#include "Mp3Manager.h"

// Buffer block: struct member order FORCES the frame layout that separate
// array decls could not reach (decl order + scope are both inert here).
// Base -0xa10: fullPath -0xa10, dirBuf -0x810, nextName -0x610, line -0x410.
struct Bufs {
    char fullPath[0x200];
    char dirBuf[0x200];
    char nextName[0x200];   // the #EXTINF: name for the next file
    char line[0x400];
};

int Mp3Manager::loadAudioFile(char* volatile filename, char* name, int seconds)   // 0x005505b3
{
    int count;

    char* ext = strrchr(*(char**)&filename, 0x2e);  // 0x005c7090
    if (ext == 0)
        goto ret0;
    if (_access(filename, 0) == -1)  // 0x005d8048
        goto ret0;
    count = 0;

    if (_stricmp(ext, ".mp3") != 0 && _stricmp(ext, ".wav") != 0) {  // 0x005ca3d0; 0x00608c70; 0x00608c2c
        if (_stricmp(ext, ".m3u") == 0) {  // 0x005ca3d0; 0x005fd684
            Bufs b;
            strcpy(b.dirBuf, filename);  // 0x005c63c0
            char* slash = strrchr(b.dirBuf, 0x5c);  // 0x005c7090
            if (slash != 0)
                slash[1] = 0;
            else
                b.dirBuf[0] = 0;
            char* fp = ((char*)fopen(filename, "rt"));  // 0x005c7486; 0x00601fe0
            if (fp != 0) {
                volatile int* const nextSeconds = (volatile int*)&filename;   // the #EXTINF: seconds for the next file, in filename's own slot
            L_resetId:
                *nextSeconds = 0;
            L_resetPrefix:
                b.nextName[0] = 0;
            L_readLoop:
                for (;;) {
                    if (((unsigned char*)fp)[0xc] & 0x10) {
                        fclose((FILE *)(fp));  // 0x005c72c1
                        goto done;
                    }
                    b.line[0] = 0;
                    fgets(b.line, 0x400, (FILE *)(fp));  // 0x005c9649
                    char* p = b.line + strlen(b.line);  // 0x005c69d0
                    while (p > b.line && *p < ' ') {
                        *p = 0;
                        p--;
                    }
                    if (b.line[0] == '#') {
                        if (_strnicmp(b.line, "#EXTINF:", 8) == 0) {  // 0x005d6660; 0x00622efc
                            *nextSeconds = atoi(b.line + 8);  // 0x005c67f6
                            char* comma = strchr(b.line, 0x2c);  // 0x005c7cf0
                            if (comma == 0)
                                goto L_resetPrefix;
                            strcpy(b.nextName, comma + 1);  // 0x005c63c0
                        }
                        goto L_readLoop;
                    }
                    if (strlen(b.line) > 3) {  // 0x005c69d0
                        if (b.line[0] == '\\' || strchr(b.line, 0x3a) != 0)  // 0x005c7cf0
                            strcpy(b.fullPath, b.line);  // 0x005c63c0
                        else
                            sprintf(b.fullPath, &g_0x0060449c, b.dirBuf, b.line);  // 0x005c5f6c
                        count += loadAudioFile(b.fullPath, b.nextName, *(int*)nextSeconds);
                        goto L_resetId;
                    }
                    goto L_readLoop;
                }
            }
        }
        goto done;
    }

    {
        AudioPlayer* entry = new AudioPlayer(filename, name, seconds, NextOrderNumber);   // 0x00550818
        Entries[EntryCount] = entry;
        count = 1;
        EntryCount++;
        NextOrderNumber++;
    }
done:
    return count;
ret0:
    return 0;
}

// Link-steering item, NOT recovered source: a never-called function that names GetFileAttributesA + CreateDirectoryA, so the
// link resolves it at eqgame's place in its DLL's import order; /OPT:REF drops the function itself.
extern "C" __declspec(dllimport) unsigned long __stdcall GetFileAttributesA(const char*);
extern "C" __declspec(dllimport) int __stdcall CreateDirectoryA(const char*, void*);
void tu_context_005505b3_1() { GetFileAttributesA(0); CreateDirectoryA(0, 0); }
