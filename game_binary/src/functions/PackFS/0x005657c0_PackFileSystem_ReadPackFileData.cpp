// 0x005657c0 PackFileSystem::ReadPackFileData
// Source shape: `rem -= n` is written BEFORE the memcpy. It is a pure register op with no store,
//      so c2 can SINK `sub ebp,eax` into the rep-movsb gap (slot B) while the accumulator load
//      still hoists into slot A -- the original 0x6a/0x71 pair. Store order then falls out as
//      accum, bufferPos, currentOffset, cursor.

#pragma optimize("t", on)

extern "C" void* __cdecl memcpy(void*, const void*, unsigned int);
#pragma intrinsic(memcpy)

extern "C" {
#pragma bss_seg(".datz$00809924")
extern "C" { unsigned int g_0x00809924; }   // 0x00809924 zero-fill: placed by its section name
#pragma bss_seg()
    __declspec(selectany) int g_0x00628d70 = 0x655c3a43;
#pragma bss_seg(".datz$00809520")
extern "C" { int g_0x00809520; }   // 0x00809520 zero-fill: placed by its section name
#pragma bss_seg()

}
void __cdecl __verify(bool condition, const char* format, ...);   // definer's C++ declaration; 0x00564c00

struct PackFSErr {
    int* rep;
    int GetArg() {
        if (rep != 0 && (unsigned int)rep[3] > 0) return rep[2];
        return 0;
    }
};

struct PackFSInner {
    virtual int refillBuffer();
    char pad_4[0x2008 - 4];
    unsigned int totalSize;
    unsigned int currentOffset;
    int bufferPos;
    int pad_2014;
    PackFSErr errorInfo;
};

struct PackFileSystem {
    PackFSInner* inner;
    int ReadPackFileData(char* destBuffer, unsigned int bytesToRead);   // 0x005657c0
};

int PackFileSystem::ReadPackFileData(char* destBuffer, unsigned int bytesToRead)   // 0x005657c0
{
    unsigned int fileSize = inner->totalSize;
    unsigned int fileOffset = inner->currentOffset;
    if (fileSize > fileOffset) {
        unsigned int avail = fileSize - fileOffset;
        if (bytesToRead > avail) bytesToRead = avail;

        char* srcPtr = destBuffer;
        destBuffer = (char*)0;
        unsigned int remainingBytes = bytesToRead;
        bytesToRead = (unsigned int)srcPtr;

        if (remainingBytes != 0) {
            do {
                PackFSInner* pi = inner;
                int innerPos = pi->bufferPos;
                unsigned int chunkSize = 0x2000 - innerPos;
                if (chunkSize != 0) {
                    if (remainingBytes < chunkSize) chunkSize = remainingBytes;
                    srcPtr = (char*)pi + innerPos + 8;
                    char* destPtr = (char*)bytesToRead;
                    remainingBytes = remainingBytes - chunkSize;
                    memcpy(destPtr, srcPtr, chunkSize);                    inner->bufferPos += chunkSize;
                    inner->currentOffset += chunkSize;
                    destBuffer = destBuffer + chunkSize;

                    bytesToRead = bytesToRead + chunkSize;
                }
                if (remainingBytes > 0) {
                    int blockSize = inner->refillBuffer();
                    if (g_0x00809924 < 0x40) {
                        *(int*)((char*)&g_0x00809520 + g_0x00809924 * 8) = (int)&g_0x00628d70;
                        *(int*)((char*)&g_0x00809520 + g_0x00809924 * 8 + 4) = 0x37D;
                        g_0x00809924++;
                    }
                    PackFSErr* e = &inner->errorInfo;
                    __verify(blockSize <= 0x2000, "Error reading %s", e->GetArg());   // 0x00564c00; 0x00628e60
                    inner->bufferPos = 0;
                }
            } while (remainingBytes != 0);
        }
        return (int)destBuffer;
    }
    return 0;
}

#pragma optimize("", on)
