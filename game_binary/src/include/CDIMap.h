// CDIMap.h -- the keyboard map: MMOBUGS's CDIMap (EQClasses.h:1419-1428; Mac DIMap.o, PPC the same), a class with only static key
// tables (so one byte) whose constructor loads keyboard.txt. Its one object is CEditWnd::m_mapKeys (MMOBUGS EQClasses.h:1643;
// 0x00809ff1), which CEditWnd's static initializer 0x005a1e90 builds and CEditWnd::HandleKeyboardMsg 0x005a3010 looks keys up on.
// Its three tables keep their address names. Our data settles two: 0x0062c170 holds the unshifted layout ("1234567890-=", "qwerty..";
// MMOBUGS's mKeymapArray) and 0x0062c270 the shifted one ("!@#$%^&*()_+", "QWERTY.."; mKeymapShiftArray), which DIMapLookupChar 0x005c36d0 reads
// when its first flag is set; so 0x0080a1dc (zero-fill, filled only from keyboard.txt) is mKeymapAltArray, read under the flag the
// caller 0x005a3010 names bCtrl.
#ifndef CDIMAP_H
#define CDIMAP_H

class CDIMap {
public:
    CDIMap();                                                                 // 0x005c35f0 (MMOBUGS, Mac)
    void LoadMappingFromFile(char*);                                          // 0x005c3610 (MMOBUGS, Mac)
    char DIMapLookupChar(unsigned int, bool, bool);                           // 0x005c36d0 (Mac)
};

#endif // CDIMAP_H
