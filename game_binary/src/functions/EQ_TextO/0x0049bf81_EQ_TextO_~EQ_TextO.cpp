#include "EQMisc.h"

// 0x0049bf81 EQ_TextO_~EQ_TextO
// The class's destructor (Mac __ZN8EQ_TextOD1Ev, PPC __dt__8EQ_TextOFv); the label had another class's: EQ_TextIO_~EQ_TextIO,
// EQ_TextIO's destructor 0x00499282.
#include "EQ_TextO.h"
EQ_TextO::~EQ_TextO()   // 0x0049bf81
{
}
