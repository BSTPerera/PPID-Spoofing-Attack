

#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <tlhelp32.h>

//get the PID of a process by name
DWORD GetPidByName(const wchar_t* pName) {
    PROCESSENTRY32W pEntry;
    HANDLE snapshot;

    pEntry.dwSize = sizeof(PROCESSENTRY32W);
    // Takes a snapshot of all processes currently running on the system.
    snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);

    if (snapshot == INVALID_HANDLE_VALUE) {
        return 0;
    }

    // Loop through each process in the snapshot.
    if (Process32FirstW(snapshot, &pEntry)) {
        do {
           
            if (wcscmp(pEntry.szExeFile, pName) == 0) {
                CloseHandle(snapshot);
                return pEntry.th32ProcessID; // Return the PID when a match is found.
            }
        } while (Process32NextW(snapshot, &pEntry));
    }

    CloseHandle(snapshot);
    return 0;
}

//main function
int main(void) {
	//declare structures for process creation
    STARTUPINFOEXA info = { 0 };
    PROCESS_INFORMATION processInfo = { 0 };

	//variables for attribute list and parent process handle
    SIZE_T cbAttributeListSize = 0;
    PPROC_THREAD_ATTRIBUTE_LIST pAttributeList = NULL;
    HANDLE hParentProcess = NULL;
    DWORD dwParentPid = 0;

    info.StartupInfo.cb = sizeof(STARTUPINFOEXA);

    // --- 1. Find the Target Parent Process ---
    // First, get the PID of the process we want to use as the fake parent
    printf("Searching for parent process 'Notepad.exe'...\n");
    dwParentPid = GetPidByName(L"Notepad.exe"); 
    if (dwParentPid == 0) {
        printf("[!] Notepad.exe not found. Please start Notepad and try again.\n"); 
        return 1; // Exit if the parent isn't running
    }
    printf("Found 'Notepad.exe' with PID: %lu\n", dwParentPid);

	//initialize the process attribute list
    InitializeProcThreadAttributeList(NULL, 1, 0, &cbAttributeListSize);
    pAttributeList = (PPROC_THREAD_ATTRIBUTE_LIST)HeapAlloc(GetProcessHeap(), 0, cbAttributeListSize);
    InitializeProcThreadAttributeList(pAttributeList, 1, 0, &cbAttributeListSize);

    // Get a handle to the parent process we found
    hParentProcess = OpenProcess(PROCESS_CREATE_PROCESS | PROCESS_DUP_HANDLE | PROCESS_QUERY_LIMITED_INFORMATION, FALSE, dwParentPid);
    if (!hParentProcess) {
        fprintf(stderr, "OpenProcess failed with error %lu\n", GetLastError());
        HeapFree(GetProcessHeap(), 0, pAttributeList); // Clean up allocated memory
        return 1;
    }

    // Set the parent process attribute in the list
    UpdateProcThreadAttribute(pAttributeList, 0, PROC_THREAD_ATTRIBUTE_PARENT_PROCESS, &hParentProcess, sizeof(HANDLE), NULL, NULL);
    info.lpAttributeList = pAttributeList;

    // --- 3. Launch the Child Process ---
    printf("\nAttempting to launch 'cherrytree.exe'...\n");

    // Define the full path to the executable
    char szCommandLine[] = "\"C:\\Program Files\\CherryTree\\mingw64\\bin\\cherrytree.exe\"";

    if (!CreateProcessA(NULL, szCommandLine, NULL, NULL, FALSE, EXTENDED_STARTUPINFO_PRESENT, NULL, NULL, &info.StartupInfo, &processInfo)) {
        fprintf(stderr, "CreateProcessA failed. Error: %lu\n", GetLastError());
    }
    else {
        printf("\n--- SUCCESS! ---\n");
        printf("  > This program's PID is:        %lu\n", GetCurrentProcessId());
        printf("  > The chosen parent's PID is:   %lu (Notepad.exe)\n", dwParentPid); 
        printf("  > The new cherrytree.exe PID is: %lu\n\n", processInfo.dwProcessId);
        printf("Check a tool like System Informer to verify the parent-child relationship!\n");

        // Close handles for the new process as we don't need to interact with it
        CloseHandle(processInfo.hProcess);
        CloseHandle(processInfo.hThread);
    }

    // a short sleep to observe the output from system informer
    printf("\nProgram will exit in 30 seconds...\n");
    Sleep(30000);

    // --- 4. Cleanup ---
    DeleteProcThreadAttributeList(pAttributeList);
    HeapFree(GetProcessHeap(), 0, pAttributeList);
    CloseHandle(hParentProcess);

    return 0;
}