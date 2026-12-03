#include <stdio.h>
#include <stdlib.h>
#include <sys/utsname.h>
#include <string.h>

/* Definitions for operating systems: https://github.com/cpredef/predef/blob/master/OperatingSystems.md */

#define MAX_STRING_LENGTH 256
#define START_BOLD_TEXT "\033[1m"
#define END_BOLD_TEXT "\033[0m"

/* Get the current account's username */
const char *get_username(void)
{
    return getenv("USER");
}

/* Get the current shell */
const char *get_shell(void)
{
    const char *shell;
    shell = getenv("TERM_PROGRAM");
    // Convert the shell name to a cleaner version
    if (strcmp(shell, "ghostty") == 0)
    {
        return "Ghostty";
    }
    else if (strcmp(shell, "Apple_Terminal") == 0)
    {
        return "Apple Terminal";
    }
    else if (strcmp(shell, "vscode") == 0)
    {
        return "Visual Studio Code";
    }
    else
    {
        return shell;
    }
}

/* Get the current model name */
int get_computer_model(char *buffer, size_t size)
{
#if defined(__linux__)
    FILE *fptr = NULL;
    fptr = fopen("/sys/devices/virtual/dmi/id/product_name", "r");
    if (fptr == NULL)
    {
        return -1;
    }
    fgets(buffer, size, fptr);
    fclose(fptr);
    size_t len = strlen(buffer);
    /* Remove newline character if present */
    if (len > 0 && buffer[len - 1] == '\n')
    {
        buffer[len - 1] = '\0';
    }
    return 0;
#else
    /* TODO: macOS can read from: system_profiler SPHardwareDataType | grep "Model Name" */
    strncpy(buffer, "Model Name Unknown", size - 1);
    return 0;
#endif
}

int main(void)
{
    // Check system information with uname and cache it
    struct utsname uts;
    uname(&uts);
    // Show username and system name
    const char *username;
    username = get_username();
    printf("\n%s%s@%s%s", START_BOLD_TEXT, username, uts.nodename, END_BOLD_TEXT);
    // Print divider
    printf("\n--------");
    // Show OS name, version, and architecture
    const char *os_name;
    os_name = uts.sysname;
    if (strcmp(os_name, "Darwin") == 0)
    {
        os_name = "macOS";
    }
    printf("\n%sOS:%s %s %s (%s)", START_BOLD_TEXT, END_BOLD_TEXT, os_name, uts.release, uts.machine);
    // Show computer model
    char model[MAX_STRING_LENGTH];
    get_computer_model(model, sizeof(model));
    printf("\n%sHost:%s %s", START_BOLD_TEXT, END_BOLD_TEXT, model);
    // Show terminal
    const char *shell;
    shell = get_shell();
    printf("\n%sTerminal:%s %s", START_BOLD_TEXT, END_BOLD_TEXT, shell);
    // Exit
    printf("\n\n");
    return 0;
}
