#include <iostream>
#include <windows.h>
#include <conio.h>
#include <random>
using namespace std;

//черепахи = потоки
volatile int f[50];

DWORD WINAPI Move(LPVOID iNum) {
    int old = 0;
    int num = (int)iNum;
    int n = num - 1;

    f[n] = num;
    Sleep(1000);

    while (n < 50) {
        random_device rd;
        mt19937 gen(rd());
        uniform_int_distribution<> dist(0, 2);

        int move = dist(gen);
        int time = ((double)rand() / RAND_MAX) * (3000 - 1000) + 1000;

        old = n;
        n += move;

        if (f[old] == num && f[old] != 50)
            f[old] = 0;

        f[n] = num;

        Sleep(time);
    }

    return 0;
}

int main()
{
    int n = 1;
    int m = 2;
    int l = 3;

    HANDLE hTread1;
    HANDLE hTread2;
    HANDLE hTread3;
    DWORD IDThread1;
    DWORD IDThread2;
    DWORD IDThread3;

    hTread1 = CreateThread(NULL, 0, Move, (void*)n, 0, &IDThread1);
    if (hTread1 == NULL)
        return GetLastError();
    hTread2 = CreateThread(NULL, 0, Move, (void*)m, 0, &IDThread2);
    if (hTread2 == NULL)
        return GetLastError();
    hTread3 = CreateThread(NULL, 0, Move, (void*)l, 0, &IDThread3);
    if (hTread3 == NULL)
        return GetLastError();

    while (true) {
        system("cls");
        int count = 0;

        for (int i = 0; i < size(f); i++) {
            cout << f[i] << " ";
            if (f[i] != 0)
                count++;
        }

        if (count == 0)
            break;
    }

    WaitForSingleObject(hTread1, INFINITE);
    WaitForSingleObject(hTread2, INFINITE);
    WaitForSingleObject(hTread3, INFINITE);

    CloseHandle(hTread1);
    CloseHandle(hTread2);
    CloseHandle(hTread3);

    return 0;
}

