#include <iostream>
using namespace std;

const int Len = 66;
const int Divs = 6;

// prototype
void subdivide(char arr[], int low, int high, int level);
void make_ruler();

int main()
{
    make_ruler();
    return 0;
}

void make_ruler()
{
    char ruler[Len];
    for (int i = 1; i < Len - 2; ++i)
        ruler[i] = ' ';
    ruler[Len - 1] = '\0';
    int max = Len - 2;
    int min = 0;
    ruler[min] = ruler[max] = '|';
    cout << ruler << endl;
    for (int idx = 1; idx <= 6; ++idx)
    {
        subdivide(ruler, min, max, idx);
        cout << ruler << endl;
        for (int jdx = idx; jdx < Len - 2; ++jdx)
            ruler[jdx] = ' ';
    }
}

void subdivide(char arr[], int low, int high, int level)
{
    if (level == 0)
        return;
    int mid = (high + low) / 2;
    arr[mid] = '|';
    subdivide(arr, low, mid, level - 1);
    subdivide(arr, mid, high, level - 1);
}