#include "../7.1.1re/7.1.1re.cpp"
#include "pch.h"
#include <cassert>
#include <iostream>
using namespace std;

int main()
{
    {
        const int rowCount = 3;
        const int colCount = 3;

        int** Q = new int* [rowCount];
        for (int i = 0; i < rowCount; i++)
            Q[i] = new int[colCount];

        Q[0][0] = 1;  Q[0][1] = 4;  Q[0][2] = 7;
        Q[1][0] = 2;  Q[1][1] = 5;  Q[1][2] = 8;
        Q[2][0] = 3;  Q[2][1] = 6;  Q[2][2] = 9;

        ChangeCols(Q, 0, 2, 0, rowCount);

        assert(Q[0][0] == 7);
        assert(Q[1][0] == 8);
        assert(Q[2][0] == 9);

        assert(Q[0][2] == 1);
        assert(Q[1][2] == 2);
        assert(Q[2][2] == 3);

        for (int i = 0; i < rowCount; i++)
            delete[] Q[i];
        delete[] Q;
    }

    return 0;
}