#include "EQ_Note.h"
// 0x0043fc5d EQ_Book_ProcessButton
// Mac (__ZN7EQ_Book13ProcessButtonEss) and PPC (ProcessButton__7EQ_BookFss) name it as our code does (EQ_Overlay slot 0,
// EQ_Book.h:24); the label and file name were ours, ScrollView_updateScrollPosition (it turns the pages, or closes the book).


#include "EQ_Book.h"

// 0x0043fc5d
void EQ_Book::ProcessButton(short isHorizontal, short scrollDirection)
{
    if (MouseDown != 0) {
        if (isHorizontal == 0)
            PressedButton = scrollDirection;
        return;
    }
    if (isHorizontal != 0)
        return;
    if ((char)Item->IsBook != 0) {
        switch (scrollDirection) {
        case 0:
            if (CurrentPage > 1)
                CurrentPage -= 2;
            break;
        case 1: {
            short rows = LineCount / 12;
            if (LineCount % 12 != 0)
                rows++;
            if (CurrentPage + 2 < rows)
                CurrentPage += 2;
            break;
        }
        case 2:
            Deactivate();   // slot 2
            break;
        }
    } else if (scrollDirection == 0) {
        Deactivate();   // slot 2
    }
}
