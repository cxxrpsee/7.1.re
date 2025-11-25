// Lab_7_1.cpp
// Лебединський Артем
// Лабораторна робота № 7.1.
// Пошук заданих елементів та впорядкування стовпчиків матриці (рекурсивно).
// Варіант 11

#include <iostream>
#include <iomanip>
#include <ctime>
using namespace std;

void Create(int** Q, int i, int j, const int rowCount, const int colCount, const int Low, const int High);
void Print(int** Q, int i, int j, const int rowCount, const int colCount);
void Sort(int** Q, const int rowCount, const int colCount, int j0, int j1);
void ChangeCols(int** Q, const int col1, const int col2, int i, const int rowCount);
void Calc(int** Q, const int rowCount, const int colCount, int i, int j, int& count, int& sum);

int main()
{
    srand((unsigned)time(NULL));

    const int rowCount = 7;
    const int colCount = 6;
    const int Low = 7;
    const int High = 62;

    int** Q = new int* [rowCount];
    for (int i = 0; i < rowCount; i++)
        Q[i] = new int[colCount];

    Create(Q, 0, 0, rowCount, colCount, Low, High);
    Print(Q, 0, 0, rowCount, colCount);

    Sort(Q, rowCount, colCount, 0, 0);
    Print(Q, 0, 0, rowCount, colCount);

    int count = 0;
    int sum = 0;
    Calc(Q, rowCount, colCount, 0, 0, count, sum);

    cout << "count = " << count << endl;
    cout << "sum   = " << sum << endl;

    Print(Q, 0, 0, rowCount, colCount);

    for (int i = 0; i < rowCount; i++)
        delete[] Q[i];
    delete[] Q;

    return 0;
}

void Create(int** Q, int i, int j, const int rowCount, const int colCount,
    const int Low, const int High)
{
    if (i == rowCount)
        return;

    Q[i][j] = Low + rand() % (High - Low + 1);

    if (j + 1 < colCount)
        Create(Q, i, j + 1, rowCount, colCount, Low, High);
    else
        Create(Q, i + 1, 0, rowCount, colCount, Low, High);
}

void Print(int** Q, int i, int j, const int rowCount, const int colCount)
{
    if (i == rowCount)
    {
        cout << endl;
        return;
    }

    cout << setw(4) << Q[i][j];

    if (j + 1 < colCount)
        Print(Q, i, j + 1, rowCount, colCount);
    else
    {
        cout << endl;
        Print(Q, i + 1, 0, rowCount, colCount);
    }
}

void ChangeCols(int** Q, const int col1, const int col2, int i, const int rowCount)
{
    if (i == rowCount)
        return;

    int tmp = Q[i][col1];
    Q[i][col1] = Q[i][col2];
    Q[i][col2] = tmp;

    ChangeCols(Q, col1, col2, i + 1, rowCount);
}

void Sort(int** Q, const int rowCount, const int colCount, int j0, int j1)
{
    if (j0 == colCount - 1)
        return;

    if (j1 == colCount - j0 - 1)
    {
        Sort(Q, rowCount, colCount, j0 + 1, 0);
        return;
    }

    int c1 = j1;
    int c2 = j1 + 1;

    bool needSwap = false;

    if (Q[0][c1] < Q[0][c2])
        needSwap = true;
    else if (Q[0][c1] == Q[0][c2] && Q[1][c1] > Q[1][c2])
        needSwap = true;
    else if (Q[0][c1] == Q[0][c2] && Q[1][c1] == Q[1][c2] && Q[2][c1] > Q[2][c2])
        needSwap = true;

    if (needSwap)
        ChangeCols(Q, c1, c2, 0, rowCount);

    Sort(Q, rowCount, colCount, j0, j1 + 1);
}

void Calc(int** Q, const int rowCount, const int colCount, int i, int j,
    int& count, int& sum)
{
    if (i == rowCount)
        return;

    if (Q[i][j] % 2 == 0 && (i + j) % 8 != 0)
    {
        sum += Q[i][j];
        count++;
        Q[i][j] = 0;
    }

    if (j + 1 < colCount)
        Calc(Q, rowCount, colCount, i, j + 1, count, sum);
    else
        Calc(Q, rowCount, colCount, i + 1, 0, count, sum);
}