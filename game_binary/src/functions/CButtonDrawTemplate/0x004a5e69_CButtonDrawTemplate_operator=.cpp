// 0x004a5e69 CButtonDrawTemplate::operator=, on the stand-in DisplaySection (see the note below)
#include "CButtonDrawTemplate.h"

// Left on purpose: this is CButtonDrawTemplate's assignment, called out of line by CXWndDrawTemplate's 0x004a5db8
// and CScrollbarTemplate's 0x004a5eba assignments. Defined as CButtonDrawTemplate::operator=, it has to be declared in
// CButtonDrawTemplate.h, and declared there out of line it changes the files that copy the class inline -- the measurement
// noted in 0x004a5db8. So it stays on DisplaySection, a CButtonDrawTemplate that adds only this link name
// (?CopyFrom@DisplaySection@@QAEPAU1@PAU1@@Z, name_va.txt); the field names are CButtonDrawTemplate's (same bytes, measured).
struct DisplaySection : CButtonDrawTemplate {
    DisplaySection* CopyFrom(DisplaySection* src);   // 0x004a5e69
};
DisplaySection* DisplaySection::CopyFrom(DisplaySection* src) {   // 0x004a5e69
    Name = src->Name;   // 0x00576140
    Normal = src->Normal;
    Pressed = src->Pressed;
    Flyby = src->Flyby;
    Disabled = src->Disabled;
    PressedFlyby = src->PressedFlyby;
    NormalDecal = src->NormalDecal;
    PressedDecal = src->PressedDecal;
    FlybyDecal = src->FlybyDecal;
    DisabledDecal = src->DisabledDecal;
    PressedFlybyDecal = src->PressedFlybyDecal;
    return this;
}