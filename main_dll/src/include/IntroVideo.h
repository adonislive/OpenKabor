// IntroVideo.h -- plays eqintro.smk (0x10025cc0..0x10026116). The names are ours.
#ifndef INTROVIDEO_H
#define INTROVIDEO_H

#include "UI.h"
#include "smack.h"

extern bool introDoubleSize;            // 0x10058930: the video is drawn twice as large (SMACKBLIT2X); nothing changes it
extern char introPath[0x200];           // 0x101c0b18: the video's path on the CD
extern Smack *introVideo;               // 0x101c0d18: the open video
extern SmackBlitter *introBlitter;      // 0x101c0d1c: the Smacker library's object that draws it

void __cdecl findCdDriveAndSetIntroPath();
void __cdecl playIntroVideo();
void __cdecl drawNextVideoFrame(HWND window, void *picture);

#endif
