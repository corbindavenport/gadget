#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/utsname.h>

/* Definitions for operating systems: https://github.com/cpredef/predef/blob/master/OperatingSystems.md */

#define MAX_STRING_LENGTH 250
#if defined(__linux__) || defined(__APPLE__)
#define START_BOLD_TEXT "\033[1m"
#define END_BOLD_TEXT "\033[0m"
#else
#define START_BOLD_TEXT ""
#define END_BOLD_TEXT ""
#endif

#if defined(__linux__) || defined(__APPLE__)
static struct utsname uts;
#endif

/* Get the current user name */
#if defined(__linux__) || defined(__APPLE__)
void get_user_name(char *dest)
{
    strncpy(dest, getenv("USER"), MAX_STRING_LENGTH - 1);
    dest[MAX_STRING_LENGTH - 1] = '\0';
}
#else
void get_user_name(char *dest)
{
    strncpy(dest, "user", MAX_STRING_LENGTH - 1);
    dest[MAX_STRING_LENGTH - 1] = '\0';
}
#endif

/* Get the computer's hostname */
#if defined(__linux__) || defined(__APPLE__)
void get_machine_name(char *dest)
{
    strncpy(dest, uts.nodename, MAX_STRING_LENGTH - 1);
    dest[MAX_STRING_LENGTH - 1] = '\0';
}
#else
void get_machine_name(char *dest)
{
    strncpy(dest, "device", MAX_STRING_LENGTH - 1);
    dest[MAX_STRING_LENGTH - 1] = '\0';
}
#endif

/* Get the operating system's name */
#if defined(__linux__) || defined(__APPLE__)
void get_os_name(char *dest)
{
    if (strcmp(uts.sysname, "Darwin") == 0)
    {
        strncpy(dest, "macOS", MAX_STRING_LENGTH - 1);
    }
    else
    {
        strncpy(dest, uts.sysname, MAX_STRING_LENGTH - 1);
    }
    dest[MAX_STRING_LENGTH - 1] = '\0';
}
#else
void get_os_name(char *dest)
{
    strncpy(dest, "Unknown", MAX_STRING_LENGTH - 1);
    dest[MAX_STRING_LENGTH - 1] = '\0';
}
#endif

/* Get the operating system's version */
/* TODO: This reports the kernel version on macOS, which doesn't match the OS version on older releases, that needs sw_vers -productVersion */
#if defined(__linux__) || defined(__APPLE__)
void get_os_version(char *dest)
{
    strncpy(dest, uts.release, MAX_STRING_LENGTH - 1);
    dest[MAX_STRING_LENGTH - 1] = '\0';
}
#else
void get_os_version(char *dest)
{
    strncpy(dest, "", MAX_STRING_LENGTH - 1);
    dest[MAX_STRING_LENGTH - 1] = '\0';
}
#endif

/* Get the operating system's architecture */
#if defined(__linux__) || defined(__APPLE__)
void get_os_arch(char *dest)
{
    strncpy(dest, uts.machine, MAX_STRING_LENGTH - 1);
    dest[MAX_STRING_LENGTH - 1] = '\0';
}
#else
void get_os_arch(char *dest)
{
    strncpy(dest, "Unknown architecture", MAX_STRING_LENGTH - 1);
    dest[MAX_STRING_LENGTH - 1] = '\0';
}
#endif

/* Get the device name */
#if defined(__linux__)
void get_device_name(char *dest)
{
    FILE *fptr = NULL;
    char temp[256];
    fptr = fopen("/sys/devices/virtual/dmi/id/product_name", "r");
    if (fptr == NULL)
    {
        strncpy(dest, "Unknown device", MAX_STRING_LENGTH - 1);
        dest[MAX_STRING_LENGTH - 1] = '\0';
    } else {
        fgets(temp, sizeof(temp), fptr);
        fclose(fptr);
        strncpy(dest, temp, MAX_STRING_LENGTH - 1);
        dest[MAX_STRING_LENGTH - 1] = '\0';
    }
}
#else
void get_device_name(char *dest)
{
    strncpy(dest, "Unknown device", MAX_STRING_LENGTH - 1);
    dest[MAX_STRING_LENGTH - 1] = '\0';
}
#endif

/* Get the current terminal shell */
#if defined(__linux__) || defined(__APPLE__)
void get_shell(char *dest)
{
    const char *shell;
    shell = getenv("TERM_PROGRAM");
    /* Convert the shell name to a cleaner version */
    if (strcmp(shell, "ghostty") == 0)
    {
        shell = "Ghostty";
    }
    else if (strcmp(shell, "Apple_Terminal") == 0)
    {
        shell = "Apple Terminal";
    }
    else if (strcmp(shell, "vscode") == 0)
    {
        shell = "Visual Studio Code";
    }
    /* Return the shell name */
    strncpy(dest, shell, MAX_STRING_LENGTH - 1);
    dest[MAX_STRING_LENGTH - 1] = '\0';
}
#else
void get_shell(char *dest)
{
    strncpy(dest, "Unknown", MAX_STRING_LENGTH - 1);
    dest[MAX_STRING_LENGTH - 1] = '\0';
}
#endif

int main(void)
{
    /* Set up strings */
    char user_name[MAX_STRING_LENGTH];
    char host_name[MAX_STRING_LENGTH];
    char os_name[MAX_STRING_LENGTH];
    char os_version[MAX_STRING_LENGTH];
    char os_arch[MAX_STRING_LENGTH];
    char device[MAX_STRING_LENGTH];
    char shell[MAX_STRING_LENGTH];
/* Initialize uname information on macOS and Linux */
#if defined(__linux__) || defined(__APPLE__)
    uname(&uts);
#endif
    /* Fill strings */
    get_user_name(user_name);
    get_machine_name(host_name);
    get_os_name(os_name);
    get_os_version(os_version);
    get_os_arch(os_arch);
    get_device_name(device);
    get_shell(shell);
    /* Show information */
    printf("\n%s%s@%s%s", START_BOLD_TEXT, user_name, host_name, END_BOLD_TEXT);
    printf("\n--------");
    printf("\n%sOS:%s %s %s (%s)", START_BOLD_TEXT, END_BOLD_TEXT, os_name, os_version, os_arch);
    printf("\n%sHost:%s %s", START_BOLD_TEXT, END_BOLD_TEXT, device);
    printf("\n%sTerminal:%s %s", START_BOLD_TEXT, END_BOLD_TEXT, shell);
    printf("\n\n");
    return 0;
}