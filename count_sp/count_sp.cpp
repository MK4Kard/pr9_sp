#include <iostream>
#include <Windows.h>
#include <conio.h>
using namespace std;

int main(int argc, char *argv[])
{
    setlocale(0, "rus");
    int ht = 0;
    char t = '0';

    HANDLE hThread;
    hThread = (HANDLE)atoi(argv[1]);
    
    while (true) {
        cout << "Приостановить/Продолжить - t" << endl;
        cin >> t;
        if (t == 't') {
            if (ht == 0) {
                SuspendThread(hThread);
                ht++;
            }
            else {
                ResumeThread(hThread);
                ht--;
            }
        }
    }

    return 0;
}