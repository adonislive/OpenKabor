// COMPILE_FLAGS: /O1

#include "EQ_Overlay.h"

#include "EQ_Book.h"

// 0x0043f1b5 EQ_Book::~EQ_Book
EQ_Book::~EQ_Book()
{
    DelButtons();
}
