#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>

#define MAX_LINE 1024

int main() {
    char line[MAX_LINE];

    while (1) {
        printf("mini-shell> ");
        fflush(stdout);

        // Read input
        if (!fgets(line, sizeof(line), stdin)) break;

        // Remove newline character
        line[strcspn(line, "\n")] = '\0';

        // Exit command
        if (strcmp(line, "exit") == 0) break;

        // Prepare command to run via PowerShell
        char command[MAX_LINE + 50];
        sprintf(command, "powershell.exe -Command \"%s\"", line);

        // Setup structures for CreateProcess
        STARTUPINFO si;
        PROCESS_INFORMATION pi;
        ZeroMemory(&si, sizeof(si));
        si.cb = sizeof(si);
        ZeroMemory(&pi, sizeof(pi));

        // Create process
        if (!CreateProcess(
                NULL,       // Application name
                command,    // Command line
                NULL, NULL, // Security attributes
                FALSE,      // Inherit handles
                0,          // Creation flags
                NULL,       // Environment
                NULL,       // Current directory
                &si, &pi)) {
            printf("Error: Unable to execute command.\n");
            continue;
        }

        // Wait for the process to finish
        WaitForSingleObject(pi.hProcess, INFINITE);

        // Close handles
        CloseHandle(pi.hProcess);
        CloseHandle(pi.hThread);
    }

    printf("Exiting mini-shell...\n");
    return 0;
}
