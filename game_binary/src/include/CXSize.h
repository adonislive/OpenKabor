// CXSize.h -- shared type.
// Fields as the files' local definitions name them; `struct` and the ctors as CXRect.h (a ctor makes it returned through a
// hidden pointer, as CSidlManager's statics return it). Included only by files that build one (other files keep their local
// definitions for now).
#ifndef CXSIZE_H
#define CXSIZE_H

struct CXSize {
    int cx, cy;
    CXSize() {}
    CXSize(int w, int h) : cx(w), cy(h) {}
};

#endif // CXSIZE_H
