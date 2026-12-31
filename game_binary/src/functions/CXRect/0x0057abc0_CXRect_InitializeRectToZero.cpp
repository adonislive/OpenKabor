
// 0x0057abc0 CXRect_z::InitializeRectToZero, the stand-in for CXRect's zeroing (the file names CXRect): sets the four sides to 0
// and returns the rect; DrawLine 0x0057a830 zeroes its owner-draw clip rect with it
struct CXRect_z {
    int left;
    int top;
    int right;
    int bottom;
    CXRect_z* InitializeRectToZero();   // 0x0057abc0
};
CXRect_z* CXRect_z::InitializeRectToZero()   // 0x0057abc0
{
    bottom = 0;
    right = 0;
    top = 0;
    left = 0;
    return this;
}
