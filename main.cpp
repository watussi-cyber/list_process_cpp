#include <stdio.h>
#include <windows.h>
#include <TlHelp32.h>

int main()
{
    PROCESSENTRY32 pe32;
    pe32.dwSize = sizeof(PROCESSENTRY32);

    HANDLE hSnapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (hSnapshot == INVALID_HANDLE_VALUE) {
        printf("Erreur CreateToolhelp32Snapshot : %lu\n", GetLastError());
        return 1;
    }

    if (Process32First(hSnapshot, &pe32)) {
        do {
            wprintf(L"Processus : %s (PID: %lu)\n", pe32.szExeFile, pe32.th32ProcessID);
        } while (Process32Next(hSnapshot, &pe32));
    }
    else {
        printf("Erreur Process32First : %lu\n", GetLastError());
    }

    CloseHandle(hSnapshot);  
    return 0;
}
