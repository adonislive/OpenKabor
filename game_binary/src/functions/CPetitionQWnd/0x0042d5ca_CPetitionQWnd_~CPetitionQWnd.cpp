#include "CPetitionQWnd.h"

// 0x0042d5ca CPetitionQWnd_~CPetitionQWnd


#include "CSidlScreenWnd.h"

typedef char CPetitionQWnd_size_check[sizeof(CPetitionQWnd) == 0xB58 ? 1 : -1];

CPetitionQWnd::~CPetitionQWnd()   // 0x0042d5ca
{
    if (Petition.id_num != -1)
        UndoCheckout(); // 0x0042e24a
}
