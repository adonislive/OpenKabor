// EQ_TextO.h -- shared class header.
// Names: the Mac binary (EQ_TextO::EQ_TextO(), ~EQ_TextO(), WriteTextHD). Signatures: the definers'.
// One object, built by InitOverlays 0x00544b75 (`new`, 0x80 bytes), pointer in 0x007f9598.
#ifndef EQ_TEXTO_H
#define EQ_TEXTO_H

#include "EQ_Overlay.h"

class EQ_TextO : public EQ_Overlay {   // vtable 0x005e79bc: slots 0-2 EQ_Overlay's, slot 3 scalar deleting dtor 0x0049bf65
public:
    EQ_TextO();                                                    // 0x0049bed6
    ~EQ_TextO();                                                   // 0x0049bf81
    void WriteTextHD(char*, int, int, short, int, int);            // 0x0049bf8c
};                                                                 // 0x80 bytes (no fields of its own)

#define g_pTextO g_0x007f9598          // 0x007f9598  the text writer overlay (CEverQuest::InitOverlays news it); declared EQ_TextO* where used

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" EQ_TextO* g_0x007f9598;   // g_pTextO

#endif // EQ_TEXTO_H
