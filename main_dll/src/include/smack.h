// smack.h -- the parts of RAD's Smacker (smackw32.dll) that eqmain uses. Function names are those of the DLL's imports;
// the fields of Smack are read off eqmain's own code, with the names the Smacker SDK is known by.
#ifndef SMACK_H
#define SMACK_H

struct Smack {
    unsigned long Version;              // +0x00
    unsigned long Width;                // +0x04
    unsigned long Height;               // +0x08
    unsigned long Frames;               // +0x0c
    unsigned long field_10[0x16];       // +0x10
    unsigned long NewPalette;           // +0x68
    unsigned char Palette[0x304];       // +0x6c
    unsigned long PalType;              // +0x370
    unsigned long field_374[3];         // +0x374
    unsigned long LastRectx;            // +0x380
    unsigned long LastRecty;            // +0x384
    unsigned long LastRectw;            // +0x388
    unsigned long LastRecth;            // +0x38c
};

struct SmackBlitter;

// The words of RAD's own smack.h, version 3.2f. SmackOpen's flags:
#define SMACKLOADEXTRA 0x100            // load the extra buffer during SmackOpen
#define SMACKNOSKIP 0x400               // don't skip frames when it falls behind
#define SMACKTRACKS 0xfe000             // play all seven sound tracks
#define SMACKAUTOEXTRA 0xffffffff       // SmackOpen's extra; not a flag
// SmackBlitOpen's type: the pixels and the size
#define SMACKBUFFER555 0x80000000
#define SMACKBUFFER565 0xc0000000
#define SMACKBLIT1X 1
#define SMACKBLIT2X 2
// SmackToBufferRect's surface
#define SMACKSURFACEFAST 0

extern "C" {
__declspec(dllimport) void __stdcall SmackBlitSetPalette(SmackBlitter *blit, void *palette, unsigned long type);
__declspec(dllimport) unsigned long __stdcall SmackDoFrame(Smack *smack);
__declspec(dllimport) unsigned long __stdcall SmackToBufferRect(Smack *smack, unsigned long surface);
__declspec(dllimport) void __stdcall SmackBlit(SmackBlitter *blit, void *to, unsigned long pitch, unsigned long toX, unsigned long toY,
    void *from, unsigned long fromPitch, unsigned long fromX, unsigned long fromY, unsigned long width, unsigned long height);
__declspec(dllimport) void __stdcall SmackNextFrame(Smack *smack);
__declspec(dllimport) unsigned long __stdcall SmackUseMMX(unsigned long flag);
__declspec(dllimport) unsigned char __stdcall SmackSoundUseDirectSound(void *sound);
__declspec(dllimport) Smack * __stdcall SmackOpen(const char *name, unsigned long flags, unsigned long extra);
__declspec(dllimport) void __stdcall SmackClose(Smack *smack);
__declspec(dllimport) void __stdcall SmackToBuffer(Smack *smack, unsigned long left, unsigned long top, unsigned long pitch,
    unsigned long height, void *buffer, unsigned long flags);
__declspec(dllimport) SmackBlitter * __stdcall SmackBlitOpen(unsigned long type);
__declspec(dllimport) unsigned long __stdcall SmackWait(Smack *smack);
__declspec(dllimport) void __stdcall SmackBlitClose(SmackBlitter *blit);
}

#endif
