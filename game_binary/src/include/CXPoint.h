// CXPoint.h -- shared type.
// Fields as the files' local definitions name them; `struct` and the ctors as CXRect.h (a ctor makes it returned through a
// hidden pointer, as CSidlManager's statics return it). Included only by files that build one (other files keep their local
// definitions for now).
#ifndef CXPOINT_H
#define CXPOINT_H

struct CXPoint {
    int x, y;
    CXPoint() { x = 0; y = 0; }
    CXPoint(int px, int py) : x(px), y(py) {}
};

#endif // CXPOINT_H
