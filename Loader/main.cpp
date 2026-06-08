#include <windows.h>
#include <iostream>
#include "Dll.h"
#include "resource.h"
#include <conio.h>


void SetupConsole()
{
    HICON hIcon = LoadIcon(GetModuleHandle(NULL), MAKEINTRESOURCE(IDI_ICON1));
    SendMessage(GetConsoleWindow(), WM_SETICON, ICON_BIG, (LPARAM)hIcon);
    SendMessage(GetConsoleWindow(), WM_SETICON, ICON_SMALL, (LPARAM)hIcon);

    HWND console = GetConsoleWindow();
    MoveWindow(console, 500, 250, 380, 100, TRUE);

    LONG style = GetWindowLong(console, GWL_STYLE);
    style &= ~WS_MAXIMIZEBOX;
    style &= ~WS_SIZEBOX;
    SetWindowLong(console, GWL_STYLE, style);

    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);

    COORD size = { 43, 15 };
    SetConsoleScreenBufferSize(hOut, size);

    SMALL_RECT rect = { 0, 0, 42, 14 };
    SetConsoleWindowInfo(hOut, TRUE, &rect);

    SetConsoleTitleA("MAGIC CHEATS");
}

bool IsProcessRunning(const char* processName)
{
    PROCESSENTRY32 entry;
    entry.dwSize = sizeof(PROCESSENTRY32);

    HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);

    if (Process32First(snapshot, &entry))
    {
        do
        {
            if (_stricmp(entry.szExeFile, processName) == 0)
            {
                CloseHandle(snapshot);
                return true;
            }
        } while (Process32Next(snapshot, &entry));
    }

    CloseHandle(snapshot);
    return false;
}


void AnimatedLine(const char* text)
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

int main()
{
    SetupConsole();

    AnimatedLine("Checking Update");
    DeleteFileA("C:\\Windows\\Temp\\MAGIC CHEATS.dll");
    AnimatedLine("Update Codes");
    if (IsProcessRunning("HD-Player.exe"))
    {
        AnimatedLine("Emulator Detected");
    }
    else
    {
        AnimatedLine("Emulator Not Detected");
        exit(0);
    }

    DLL();
    AnimatedLine("Panel Injected");

    _getch();
    return 0;
}
