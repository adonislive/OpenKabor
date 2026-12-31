
// 0x005566b9 isObjectInvalid
struct stub_ioi_v { char p[0x08]; int validField; int isObjectInvalid(); };   // 0x005566b9
#include "Util.h"
int Util::isObjectInvalid()   // 0x005566b9
{ return ((stub_ioi_v*)this)->validField == 0; }
