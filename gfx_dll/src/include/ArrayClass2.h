/* ArrayClass2.h -- an array in pages, the same class as eqgame's (its names are used): page size, mask, shift, the pages, how
   many elements, how many pages, and whether it is usable. */
#ifndef ARRAYCLASS2_H
#define ARRAYCLASS2_H
#include <windows.h>

template <class T> class ArrayClass2 {
public:
    ArrayClass2() { Init(0x20); }
    void Init(int pageSize)
    {
        PageSize = 1;
        PageShift = 0;
        while (PageSize < pageSize) {
            PageSize <<= 1;
            PageShift++;
        }
        PageMask = PageSize - 1;
        Pages = NULL;
        Count = 0;
        PageCount = 0;
        Valid = true;
    }
    ~ArrayClass2() { Reset(); }
    void Reset()
    {
        for (int i = 0; i < PageCount; i++)
            delete[] Pages[i];
        delete[] Pages;
        Pages = 0;
        PageCount = 0;
        Count = 0;
    }
    T& GetElementRefIdx(int index) const { return Pages[(int)(index >> PageShift)][(int)(index & PageMask)]; }
    T& operator[](int index) const { return GetElementRefIdx(index); }
    void Assure(int count);             /* makes room for count elements */
    void SetElementIdx(int index, const T& element)
    {
        if (index >= 0) {
            if (index >= Count) {
                Assure(index + 1);
                if (Valid)
                    Count = index + 1;
            }
            if (Valid)
                GetElementRefIdx(index) = element;
        }
    }
    void DeleteElement(int index)
    {
        if (index >= 0 && index < Count && Pages != NULL) {
            for (int i = index; i < Count - 1; i++)
                GetElementRefIdx(i) = GetElementRefIdx(i + 1);
            Count--;
        }
    }
    ArrayClass2<T>& operator=(const ArrayClass2<T>& other)
    {
        if (this != &other) {
            SetCount(0);
            if (other.Count) {
                Assure(other.Count);
                if (Valid)
                    for (int i = 0; i < other.Count; i++) {
                        const T& from = other.GetElementRefIdx(i);
                        T& to = GetElementRefIdx(i);

                        to = from;
                    }
                Count = other.Count;
            }
        }
        return *this;
    }
    int GetCount() const { return Count; }
    void AddElement(const T& element) { SetElementIdx(Count, element); }
    void SetCount(int count)
    {
        Assure(count);
        if (Pages != NULL)
            Count = count;
    }

    int PageSize;                       /* +0x00: how many elements a page holds, a power of 2 */
    int PageMask;                       /* +0x04: PageSize - 1: these bits of an index are the place in its page */
    int PageShift;                      /* +0x08: the bits above them are the page's number */
    T** Pages;                          /* +0x0c */
    int Count;                          /* +0x10: how many elements */
    int PageCount;                      /* +0x14: how many pages */
    bool Valid;                         /* +0x18: false once there was no memory; then it stays empty */
};                                      /* 0x1c bytes */

/* behind the class: only then does an extern template line keep it out of an object */
template <class T> void ArrayClass2<T>::Assure(int count)
{
    if (Valid && count > 0) {
        int pageCount = ((count - 1) >> PageShift) + 1;

        if (pageCount > PageCount) {
            T** pages = new T*[pageCount];

            if (pages == NULL) {
                Valid = 0;
            } else {
                int i;

                for (i = 0; i < PageCount; i++)
                    pages[i] = Pages[i];
                for (i = PageCount; i < pageCount; i++) {
                    pages[i] = new T[PageSize];
                    if (pages[i] == NULL) {
                        Valid = 0;
                        break;
                    }
                }
                if (Valid) {
                    delete[] Pages;
                    Pages = pages;
                    PageCount = pageCount;
                }
            }
        }
        if (!Valid)
            Reset();
    }
}
#endif
