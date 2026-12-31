struct CXRect_and {
    int Left;
    int Top;
    int Right;
    int Bottom;
    CXRect_and Intersect(CXRect_and other) const;   // 0x00437651
};

CXRect_and CXRect_and::Intersect(CXRect_and other) const   // 0x00437651
{
    CXRect_and result;
    result.Left = -1;
    result.Top = -1;
    result.Right = -1;
    result.Bottom = -1;

    int d = 1;
    int thisRight = this->Right + (d - 1);
    if (thisRight >= other.Left &&
        this->Left + (d - 1) <= other.Right + (d - 1) &&
        this->Top <= other.Bottom &&
        this->Bottom + (d - 1) >= other.Top + (d - 1))
    {
        int left = this->Left;
        if (left <= other.Left) left = other.Left;
        result.Left = left;

        result.Top = this->Top;
        if (this->Top <= other.Top + (d - 1)) result.Top = other.Top + (d - 1);

        result.Right = thisRight;
        if (thisRight >= other.Right + (d - 1)) result.Right = other.Right + (d - 1);

        result.Bottom = this->Bottom;
        if (this->Bottom >= other.Bottom) result.Bottom = other.Bottom;
    }
    return result;
}
