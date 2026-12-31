/* 0x1002b140 _t3dReadDataFromBinaryFile: the next size bytes of the world file, through its read buffer. Gives 0, or -49858 when
   there are not that many. The DLL's own mistakes: a file outside a pack is opened again, and so read from its start, each time the
   buffer (0xfa000 bytes) is empty, so only one that fits into it comes in right, and the handle from the time before is never closed;
   and of a file in a pack a full buffer is counted even when fewer bytes came, so one that ends too early goes unnoticed. */
#include <string.h>
#include "WorldFile.h"

#define BUFFER_SIZE 0xfa000

__declspec(dllimport) void* __stdcall CreateFileA(const char* name, unsigned int access, unsigned int share, void* security,
                                                  unsigned int create, unsigned int flags, void* pattern);
__declspec(dllimport) int __stdcall ReadFile(void* handle, void* to, unsigned int size, unsigned int* got, void* overlapped);
__declspec(dllimport) int __stdcall CloseHandle(void* handle);
FastFile* __cdecl t3dFastFileOpen(FastFilePack* pack, const char* name);   /* 0x1002a150 */
int __cdecl t3dFastFileClose(FastFile* file);                                 /* 0x1002a2e0 */
int __cdecl t3dFastFileRead(FastFile* file, void* to, int size);              /* 0x1002a320 */
int __cdecl t3dFastFileGetEOF(FastFile* file);                                /* 0x1002a580 */

int __cdecl _t3dReadDataFromBinaryFile(T3D_BINARYLOADCONTEXT* file, void* to, unsigned int size)   /* 0x1002b140 */
{
    unsigned int tries = 0;
    int result;
    unsigned int count, left;

    while (size > 0) {
        if (file->bytesWaiting > 0) {
            count = size;
            if (file->bytesWaiting < size)
                count = file->bytesWaiting;
            left = count;
            if (file->readPosition + left > BUFFER_SIZE) {
                unsigned int first = BUFFER_SIZE - file->readPosition;
                memcpy(to, (char*)file->buffer + file->readPosition, first);
                to = (char*)to + first;
                left -= first;
                file->readPosition = 0;
            }
            memcpy(to, (char*)file->buffer + file->readPosition, left);
            to = (char*)to + left;
            file->readPosition += left;
            if (file->readPosition >= BUFFER_SIZE)
                file->readPosition -= BUFFER_SIZE;
            file->bytesWaiting -= count;
            size -= count;
        } else if (!file->bEndOfFile) {
            int atEnd = 0;
            FastFile* packed = file->packedFile;
            void* handle = 0;
            unsigned int got = 0;

            if (!packed) {
                if (file->packFile) {
                    packed = t3dFastFileOpen(file->packFile, file->name);
                    if (!packed) {
                        file->bEndOfFile = 1;
                        goto close;
                    }
                    file->packedFile = packed;
                } else {
                    /* GENERIC_READ, FILE_SHARE_READ, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL */
                    handle = CreateFileA(file->name, 0x80000000, 1, 0, 3, 0x80, 0);
                    if (handle == (void*)-1) {
                        file->bEndOfFile = 1;
                        goto close;
                    }
                }
            }
            if (!file->bEndOfFile) {
                count = BUFFER_SIZE - file->bytesWaiting;
                if (count > 0x4000) {           /* always: the buffer is empty here */
                    unsigned int at = file->readPosition + file->bytesWaiting;
                    unsigned int part;
                    if (at > BUFFER_SIZE)
                        at -= BUFFER_SIZE;
                    part = count;
                    if (packed) {
                        unsigned int total = t3dFastFileGetEOF(packed);
                        if (count > total) {
                            part = total;
                            atEnd = 1;
                        }
                        if (part + at > BUFFER_SIZE) {
                            unsigned int first = BUFFER_SIZE - at;
                            if (!t3dFastFileRead(packed, (char*)file->buffer + at, first)) {
                                file->bEndOfFile = 1;
                                goto close;
                            }
                            part -= first;
                            at = 0;
                        }
                        if (!t3dFastFileRead(packed, (char*)file->buffer + at, part)) {
                            file->bEndOfFile = 1;
                            goto close;
                        }
                    } else {
                        if (at + count > BUFFER_SIZE) {
                            unsigned int first = BUFFER_SIZE - at;
                            if (!ReadFile(handle, (char*)file->buffer + at, first, &got, 0)) {
                                file->bEndOfFile = 1;
                                goto close;
                            }
                            if (got < first) {
                                atEnd = 1;
                                count = got;
                                goto added;
                            }
                            part = count - first;
                            at = 0;
                        }
                        if (part > 0) {
                            if (!ReadFile(handle, (char*)file->buffer + at, part, &got, 0)) {
                                file->bEndOfFile = 1;
                                goto close;
                            }
                            if (got < part) {
                                atEnd = 1;
                                count += got - part;
                            }
                        }
                    }
added:
                    file->bytesWaiting += count;
                    if (atEnd)
                        file->bEndOfFile = 1;
                }
            }
close:
            if (file->bEndOfFile) {
                if (packed)
                    t3dFastFileClose(packed);
                else if (handle)
                    CloseHandle(handle);
                file->packedFile = 0;
                file->bClosed = 1;
            }
        } else if (tries++ > 3)             /* the file is at its end, so nothing more comes in these rounds */
            break;
    }
    if (size)
        result = -49858;
    else
        result = 0;
    return result;
}
