#include "EQ_Spell.h"
// 0x004d71a1 EQ_Spell_~EQ_Spell
EQ_Spell::~EQ_Spell() {
    ::operator delete(Name); ::operator delete(Target);  // 0x005c63b3
    ::operator delete(Extra); ::operator delete(YouCast);  // 0x005c63b3
    ::operator delete(OtherCasts); ::operator delete(CastOnYou);  // 0x005c63b3
    ::operator delete(CastOnAnother); ::operator delete(WearOff);  // 0x005c63b3
}
