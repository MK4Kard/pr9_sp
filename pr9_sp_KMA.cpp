#include <iostream>
#include <Windows.h>
#include <conio.h>
using namespace std;

int _count;

void TimeCount() {
    while (true) {
        _count++;
        Sleep(1000);
        cout << "count-" << _count << endl;
    }
}

int main()
{
    setlocale(0, "rus");
    char c = '0';

    wchar_t count_pr[85] = L"C:\\Users\\DNS\\OneDrive\\Рабочий стол\\Доделывать\\pr9_sp_KMA\\x64\\Debug\\count_sp.exe ";
    wchar_t count_hpr[86] = L"";

    wchar_t word[] = L"C:\\Program Files (x86)\\Microsoft Office\\root\\Office16\\WINWORD.EXE ";
    wchar_t excel[] = L"C:\\Program Files (x86)\\Microsoft Office\\root\\Office16\\EXCEL.EXE ";
    wchar_t paint[] = L"C:\\Program Files\\WindowsApps\\Microsoft.Paint_11.2509.441.0_x64__8wekyb3d8bbwe\\PaintApp\\mspaint.exe ";
    wchar_t notepad[] = L"C:\\Program Files\\WindowsApps\\Microsoft.WindowsNotepad_11.2508.38.0_x64__8wekyb3d8bbwe\\Notepad\\Notepad.exe ";

    HANDLE hThread;
    DWORD IdThread;

    hThread = CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)TimeCount, NULL, 0, &IdThread);

    if (hThread == NULL) {
        return GetLastError();
    }

    if (!SetHandleInformation(
        hThread,
        HANDLE_FLAG_INHERIT,
        HANDLE_FLAG_INHERIT
    )) {
        return GetLastError();
    }

    STARTUPINFO si;
    STARTUPINFO si_count;
    PROCESS_INFORMATION piApp[100];
    PROCESS_INFORMATION piCount;

    ZeroMemory(&si, sizeof(STARTUPINFO));
    si.cb = sizeof(STARTUPINFO);
    ZeroMemory(&si_count, sizeof(STARTUPINFO));
    si_count.cb = sizeof(STARTUPINFO);

    _itow_s((int)hThread, count_hpr, 10);
    wcscat_s(count_pr, count_hpr);

    if (!CreateProcess(NULL, count_pr, NULL, NULL, TRUE, CREATE_NEW_CONSOLE, NULL, NULL, &si_count, &piCount)) {
        cout << "Не создан" << endl;
        _getch();
        return 0;
    }

    int i = 0;

    while (true) {
        cout << "Какое приложение открыть:\n1 - Word\n2 - Excel\n3 - Paint\n4 - NotePad\nЗакрыть d" << endl;
        cin >> c;
        if (c == '1') {
            i++;
            if (!CreateProcess(word, NULL, NULL, NULL, FALSE, CREATE_NEW_CONSOLE, NULL, NULL, &si, &piApp[i])) {
                cout << "Не создан" << endl;
                _getch();
                return 0;
            }

            cout << "Открытие" << endl;
        }
        else if (c == '2') {
            i++;
            if (!CreateProcess(excel, NULL, NULL, NULL, FALSE, CREATE_NEW_CONSOLE, NULL, NULL, &si, &piApp[i])) {
                cout << "Не создан" << endl;
                _getch();
                return 0;
            }

            cout << "Открытие" << endl;
        }
        else if (c == '3') {
            i++;
            if (!CreateProcess(paint, NULL, NULL, NULL, FALSE, CREATE_NEW_CONSOLE, NULL, NULL, &si, &piApp[i])) {
                cout << "Не создан" << endl;
                _getch();
                return 0;
            }

            cout << "Открытие" << endl;
        }
        else if (c == '4') {
            i++;
            if (!CreateProcess(notepad, NULL, NULL, NULL, FALSE, CREATE_NEW_CONSOLE, NULL, NULL, &si, &piApp[i])) {
                cout << "Не создан" << endl;
                _getch();
                return 0;
            }

            cout << "Открытие" << endl;
        }
        else if (c == 'd') {
            while (true) {
                cout << "Нажмите 't' для закрытия" << endl;
                if (_getch() == 't') {
                    if (i != 0) {
                        TerminateProcess(piApp[i].hProcess, 1);
                        cout << "Закрытие" << endl;
                        i--;
                        break;
                    }
                    else {
                        cout << "Откройте приложение" << endl;
                        break;
                    }
                }
            }
        }
    }

    CloseHandle(piApp[i].hThread);
    CloseHandle(piApp[i].hProcess);
    CloseHandle(piCount.hThread);
    CloseHandle(piCount.hProcess);

    return 0;
}
