#include <windows.h>
#include <iostream>
#include <string>

bool InjectDLL(DWORD processId, const char* dllPath) {
    HANDLE hProcess = OpenProcess(PROCESS_ALL_ACCESS, FALSE, processId);
    if (!hProcess) return false;

    void* pLibPath = VirtualAllocEx(hProcess, NULL, strlen(dllPath) + 1, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
    if (!pLibPath) return false;

    if (!WriteProcessMemory(hProcess, pLibPath, dllPath, strlen(dllPath) + 1, NULL)) {
        VirtualFreeEx(hProcess, pLibPath, 0, MEM_RELEASE);
        CloseHandle(hProcess);
        return false;
    }

    HANDLE hThread = CreateRemoteThread(hProcess, NULL, 0, (LPTHREAD_START_ROUTINE)LoadLibraryA, pLibPath, 0, NULL);
    if (!hThread) {
        VirtualFreeEx(hProcess, pLibPath, 0, MEM_RELEASE);
        CloseHandle(hProcess);
        return false;
    }

    WaitForSingleObject(hThread, INFINITE);
    CloseHandle(hThread);
    VirtualFreeEx(hProcess, pLibPath, 0, MEM_RELEASE);
    CloseHandle(hProcess);
    return true;
}

int main() {

    const char* exePath = "BloodStrike.exe";
    const char* dllName = "STARCOOL.dll";

    STARTUPINFOA si = { sizeof(si) };
    PROCESS_INFORMATION pi;
    ZeroMemory(&si, sizeof(si));
    si.cb = sizeof(si);
    ZeroMemory(&pi, sizeof(pi));

    std::cout << "========================================" << std::endl;
    std::cout << "      STARCOOL -  Loader       " << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << "[*] Starting game: " << exePath << " (Suspended)" << std::endl;


    if (CreateProcessA(exePath, NULL, NULL, NULL, FALSE, 0, NULL, NULL, &si, &pi)) {

        std::cout << "[+] Game started. PID: " << pi.dwProcessId << std::endl;


        std::cout << "[*] Waiting 3 seconds for game assets to load..." << std::endl;
        Sleep(3000);

        std::cout << "[*] Injecting: " << dllName << "..." << std::endl;


        char fullDllPath[MAX_PATH];
        GetFullPathNameA(dllName, MAX_PATH, fullDllPath, NULL);


        if (InjectDLL(pi.dwProcessId, fullDllPath)) {
            std::cout << "[+] Injection Success!" << std::endl;
        } else {
            std::cout << "[-] Injection Failed! Error: " << GetLastError() << std::endl;
            // TerminateProcess(pi.hProcess, 0); // Opsional
            return 1;
        }

        CloseHandle(pi.hProcess);
        CloseHandle(pi.hThread);
        std::cout << "[!] Done. You can close this window." << std::endl;
    } else {
        std::cout << "[-] Failed to launch game. Error: " << GetLastError() << std::endl;
        std::cout << "[!] Make sure this loader is in the same folder as BloodStrike.exe" << std::endl;
    }

    Sleep(3000);
    return 0;
}
