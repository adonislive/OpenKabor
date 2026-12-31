// EQ_Image.h -- shared class header.
// Image element: 0x14 bytes (`new 0x14` in EQ_Overlay::AddImage 0x0046a2e4, element array 0x0079541c).
// Names and signatures (class work): eqgame.exe first -- thiscall on the 0x14-byte image, RET N,
// draw(2)'s callers pass a RECT built by SetRect (0x0044c3f2), draw(4) never reads its arguments 2-3, no
// destructor in eqgame (the next function after 0x0044fcb7 is EQ_ItemData's ctor; #45.1); then Mac / PPC
// (EQ_Image.cpp: EQ_Image(EQ_Istruct*), Update(EQ_Istruct*), draw(tagRECT*, int), draw(tagRECT*, short,
// short, int), DrawImage(tagRECT*, int); the short / short is theirs, eqgame cannot show it).
// Was: EQ_Image(void*), UpdateOverlayElementPosition(void*); the draws on stand-ins.
#ifndef EQ_IMAGE_H
#define EQ_IMAGE_H

struct tagRECT;
class EQ_Istruct;   // the image's source record (Mac / PPC name): a RECT at +0x00, the overlay at +0x10 (eqgame)

class EQ_Image {
public:
    EQ_Image(EQ_Istruct*);                                         // 0x0044fc41
    void draw(tagRECT*, short, short, int);                        // 0x0044fc5e
    void draw(tagRECT*, int);                                      // 0x0044fc9b
    void Update(EQ_Istruct*);                                      // 0x0044fcb7

    char  Unknown000[0x14];                                        // +0x00
};                                                                 // 0x14 bytes

void DrawImage(tagRECT*, int);                                     // 0x0044fc0c (free function of EQ_Image.cpp)

#endif // EQ_IMAGE_H
