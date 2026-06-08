#include <windows.h>
#include <wininet.h>
#include <iostream>
#include <string>
#include <sstream>
#include <TlHelp32.h>
#include <codecvt>
#include <locale>
#include <shlwapi.h> 

#pragma comment(lib, "wininet.lib")
#pragma comment(lib, "shlwapi.lib")
#pragma comment(lib, "urlmon.lib")

DWORD GetProcessId(const char* processName)
{
    DWORD processId = 0;
    HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snapshot != INVALID_HANDLE_VALUE)
    {
        PROCESSENTRY32 processEntry = { sizeof(PROCESSENTRY32) };
        if (Process32First(snapshot, &processEntry))
        {
            do
            {
                if (strcmp(processEntry.szExeFile, processName) == 0)
                {
                    processId = processEntry.th32ProcessID;
                    break;
                }
            } while (Process32Next(snapshot, &processEntry));
        }
        CloseHandle(snapshot);
    }
    return processId;
}

bool DownloadFile(const char* url, const char* filePath)
{
    HRESULT hr = URLDownloadToFile(NULL, url, filePath, 0, NULL);
    return SUCCEEDED(hr);
}

bool InjectDLL(DWORD processId, const char* dllPath)
{
    HANDLE hProcess = OpenProcess(PROCESS_ALL_ACCESS, FALSE, processId);
    if (hProcess == NULL)
        return false;

    LPVOID pDllPath = VirtualAllocEx(hProcess, NULL, (strlen(dllPath) + 1) * sizeof(char), MEM_COMMIT, PAGE_READWRITE);
    if (pDllPath == NULL)
    {
        CloseHandle(hProcess);
        return false;
    }

    if (!WriteProcessMemory(hProcess, pDllPath, (LPVOID)dllPath, (strlen(dllPath) + 1) * sizeof(char), NULL))
    {
        VirtualFreeEx(hProcess, pDllPath, 0, MEM_RELEASE);
        CloseHandle(hProcess);
        return false;
    }

    HANDLE hThread = CreateRemoteThread(hProcess, NULL, 0, (LPTHREAD_START_ROUTINE)LoadLibraryA, pDllPath, 0, NULL);
    if (hThread == NULL)
    {
        VirtualFreeEx(hProcess, pDllPath, 0, MEM_RELEASE);
        CloseHandle(hProcess);
        return false;
    }

    WaitForSingleObject(hThread, INFINITE);

    VirtualFreeEx(hProcess, pDllPath, 0, MEM_RELEASE);
    CloseHandle(hThread);
    CloseHandle(hProcess);

    return true;
}

std::string wstring_to_string(const std::wstring& wstr)
{
    std::wstring_convert<std::codecvt_utf8<wchar_t>> converter;
    return converter.to_bytes(wstr);
}

bool FileExists(const char* filePath)
{
    return PathFileExistsA(filePath);
}


void AnimatedLine(const std::string& text)
{
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);

    SetConsoleTextAttribute(h, 7);
    std::cout << "[+] ";

    for (int i = 0; text[i] != '\0'; i++)
    {
        std::cout << text[i] << std::flush; 
        Sleep(25);
    }

    std::cout << std::endl;
    Sleep(450);
}

void DLL()
{
    std::string url = "https://raw.githubusercontent.com/luciviq3439/x86/refs/heads/main/MAGIC%20CHEATS%20X86.dll";
    std::string dllPath = "C:\\Windows\\Temp\\MAGIC CHEATS.dll";

    if (!FileExists(dllPath.c_str()))
    {
        if (DownloadFile(url.c_str(), dllPath.c_str()))
        {

        }
        else
        {

            return;
        }
    }
    else
    {

    }



    std::wstring processName = L"HD-Player.exe";
    std::string processNameStr = wstring_to_string(processName);
    DWORD processId = GetProcessId(processNameStr.c_str());

    if (processId)
    {
        std::string msg = "Process Detected | PID: " + std::to_string(processId);
        AnimatedLine(msg);

        if (InjectDLL(processId, dllPath.c_str()))
        {

        }
        else
        {

        }
    }
    else
    {

    }
}

