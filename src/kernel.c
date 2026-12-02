#include <stddef.h>
#include <string.h>
#include <stdio.h>
#include "types.h"
#include "memory.h"
#include "process.h"
#include "syscalls.h"
#include "fs.h"
#include "io.h"
#include "appstore.h"
#include "kernel.h"

MemoryManager  kmem;
ProcTable       proctab;
FileSystem      fs;
IOState         io;
AppStore        appstore;

void kernelmain(uint32_t magic, uint32_t addr) {
    (void)magic; (void)addr;
    con_init(&io);
    con_clear(&io);
    con_print(&io, "=========================================", COLOR_LIGHTGREEN);
    con_putchar(&io, 10, COLOR_WHITE);
    con_print(&io, "  STAR OS KERNEL", COLOR_WHITE);
    con_putchar(&io, 10, COLOR_WHITE);
    con_print(&io, "  Build 2026 - Copyright", COLOR_LIGHTBLUE);
    con_putchar(&io, 10, COLOR_WHITE);
    con_print(&io, "=========================================", COLOR_LIGHTGREEN);
    con_putchar(&io, 10, COLOR_WHITE);
    con_print(&io, "[KERNEL] Initializing memory manager...", COLOR_CYAN);
    con_putchar(&io, 10, COLOR_WHITE);
    mem_init(&kmem, 0x100000, 16 * 1024 * 1024);
    con_print(&io, "[KERNEL] Initializing process manager...", COLOR_CYAN);
    con_putchar(&io, 10, COLOR_WHITE);
    proc_init(&proctab);
    con_print(&io, "[KERNEL] Initializing file system...", COLOR_CYAN);
    con_putchar(&io, 10, COLOR_WHITE);
    fs_init(&fs, &kmem, &proctab);
    con_print(&io, "[KERNEL] Initializing app store...", COLOR_CYAN);
    con_putchar(&io, 10, COLOR_WHITE);
    appstore_init(&appstore, &fs, &kmem, &proctab);
    con_print(&io, "[KERNEL] Setting up syscalls...", COLOR_CYAN);
    con_putchar(&io, 10, COLOR_WHITE);
    con_print(&io, "[KERNEL]  OS booted successfully!", COLOR_LIGHTGREEN);
    con_putchar(&io, 10, COLOR_WHITE);
    con_print(&io, "[KERNEL]  Type 'help' for available commands", COLOR_LIGHTCYAN);
    con_putchar(&io, 10, COLOR_WHITE);
    con_print(&io, "[KERNEL]  Ready...", COLOR_CYAN);
    con_putchar(&io, 10, COLOR_WHITE);
    shell(&proctab, &fs, &kmem, &io);
}

void boot_gdt(void) {}
void boot_idt(void) {}
void enable_paging(MemoryManager *mm) {
    if (!mm) return;
    activate_page_table((uint64_t)mm->page_directory);
}
void timer_handler(void) {
    proctab.last_switch++;
}

void shell(ProcTable *pt, FileSystem *fs, MemoryManager *mm, IOState *io) {
    char input[MAX_LINE];
    char cmd[MAX_LINE];
    char arg[MAX_LINE];
    while (1) {
        con_print(io, "StarOS> ", COLOR_LIGHTGREEN);
        uint64_t len = 0;
        while (len < MAX_LINE - 1) {
            uint8_t sc = con_readkey(io);
            if (sc == 0) continue;
            if (sc == SC_ENTER || sc == 0x0A) {
                con_putchar(io, 10, COLOR_WHITE);
                break;
            } else if (sc == SC_BACKSPACE) {
                if (len > 0) {
                    len--;
                    if (input[len] != 0) {
                        input[len] = 0;
                        con_putchar(io, 8, COLOR_WHITE);
                        con_putchar(io, 32, COLOR_WHITE);
                        con_putchar(io, 8, COLOR_WHITE);
                    }
                }
            } else if (sc >= 32 && sc < 127) {
                input[len++] = (char)sc;
                con_putchar(io, (char)sc, COLOR_WHITE);
            }
        }
        input[len] = 0;
        if (len == 0) continue;
        char *p = input;
        char *cmd = p;
        while (*p && *p != ' ' && *p != 9) p++;
        if (*p == ' ') { *p = 0; p++; }
        char *arg = p;
        if (strcmp(cmd, "help") == 0) {
            con_print(io, "Available commands:", COLOR_LIGHTBLUE);
            con_putchar(io, 10, COLOR_WHITE);
            con_print(io, "  help        - Show this help message", COLOR_CYAN);
            con_putchar(io, 10, COLOR_WHITE);
            con_print(io, "  ls          - List files in /apps", COLOR_CYAN);
            con_putchar(io, 10, COLOR_WHITE);
            con_print(io, "  cd <dir>    - Change directory", COLOR_CYAN);
            con_putchar(io, 10, COLOR_WHITE);
            con_print(io, "  pwd         - Print working directory", COLOR_CYAN);
            con_putchar(io, 10, COLOR_WHITE);
            con_print(io, "  echo <msg>  - Print message", COLOR_CYAN);
            con_putchar(io, 10, COLOR_WHITE);
            con_print(io, "  run <app>   - Run an application", COLOR_CYAN);
            con_putchar(io, 10, COLOR_WHITE);
            con_print(io, "  install <app> - Install from store", COLOR_CYAN);
            con_putchar(io, 10, COLOR_WHITE);
            con_print(io, "  list        - List installed apps", COLOR_CYAN);
            con_putchar(io, 10, COLOR_WHITE);
            con_print(io, "  status      - Show OS status", COLOR_CYAN);
            con_putchar(io, 10, COLOR_WHITE);
            con_print(io, "  clear       - Clear the screen", COLOR_CYAN);
            con_putchar(io, 10, COLOR_WHITE);
            con_print(io, "  exit        - Shut down", COLOR_CYAN);
            con_putchar(io, 10, COLOR_WHITE);
            con_putchar(io, 10, COLOR_WHITE);
        } else if (strcmp(cmd, "ls") == 0) {
            con_print(io, "Apps in /apps:", COLOR_CYAN);
            con_putchar(io, 10, COLOR_WHITE);
            con_print(io, "  calculator    calculator app", COLOR_WHITE);
            con_putchar(io, 10, COLOR_WHITE);
            con_print(io, "  textedit      text editor", COLOR_WHITE);
            con_putchar(io, 10, COLOR_WHITE);
            con_print(io, "  fileman       file manager", COLOR_WHITE);
            con_putchar(io, 10, COLOR_WHITE);
            con_print(io, "  clock         digital clock", COLOR_WHITE);
            con_putchar(io, 10, COLOR_WHITE);
            con_print(io, "  notepad       notepad app", COLOR_WHITE);
            con_putchar(io, 10, COLOR_WHITE);
            con_print(io, "  make          shell script maker", COLOR_WHITE);
            con_putchar(io, 10, COLOR_WHITE);
            con_print(io, "  var         variable manager", COLOR_WHITE);
            con_putchar(io, 10, COLOR_WHITE);
        } else if (strcmp(cmd, "cd") == 0) {
            if (arg[0] == 0) {
                con_print(io, "cd: missing argument", COLOR_LIGHTRED);
            } else {
                fs_chdir(fs, arg);
                con_print(io, "Changed to: ", COLOR_CYAN);
                con_print(io, arg, COLOR_WHITE);
                con_putchar(io, 10, COLOR_CYAN);
            }
        } else if (strcmp(cmd, "pwd") == 0) {
            con_print(io, "Current directory: /apps", COLOR_CYAN);
            con_putchar(io, 10, COLOR_WHITE);
        } else if (strcmp(cmd, "echo") == 0) {
            char *msg = arg;
            con_print(io, "ECHO: ", COLOR_CYAN);
            con_print(io, msg, COLOR_WHITE);
            con_putchar(io, 10, COLOR_CYAN);
        } else if (strcmp(cmd, "run") == 0) {
            if (arg[0] == 0) {
                con_print(io, "run: missing app name", COLOR_LIGHTRED);
            } else {
                if (appstore_run(&appstore, arg) == 0) {
                    con_print(io, "Running: ", COLOR_GREEN);
                    con_print(io, arg, COLOR_WHITE);
                    con_putchar(io, 10, COLOR_GREEN);
                } else {
                    con_print(io, "run: app not found", COLOR_LIGHTRED);
                    con_putchar(io, 10, COLOR_WHITE);
                }
            }
        } else if (strcmp(cmd, "install") == 0) {
            if (arg[0] == 0) {
                con_print(io, "install: missing app name", COLOR_LIGHTRED);
            } else {
                if (appstore_install(&appstore, arg) == 0) {
                    con_print(io, "Installed: ", COLOR_GREEN);
                    con_print(io, arg, COLOR_WHITE);
                    con_putchar(io, 10, COLOR_GREEN);
                } else {
                    con_print(io, "install: app not found", COLOR_LIGHTRED);
                    con_putchar(io, 10, COLOR_WHITE);
                }
            }
        } else if (strcmp(cmd, "list") == 0) {
            char buf[1024];
            appstore_list(&appstore, buf, sizeof(buf));
            con_print(io, buf, COLOR_WHITE);
        } else if (strcmp(cmd, "status") == 0) {
            con_print(io, "OS: CIT211", COLOR_CYAN);
            con_putchar(io, 10, COLOR_WHITE);
            con_print(io, "Build: 2026", COLOR_CYAN);
            con_putchar(io, 10, COLOR_WHITE);
            char buf[32];
            snprintf(buf, sizeof(buf), "Processes: %d", pt->count);
            con_print(io, buf, COLOR_CYAN);
            con_putchar(io, 10, COLOR_WHITE);
            con_print(io, "Memory: 16 MB", COLOR_CYAN);
            con_putchar(io, 10, COLOR_WHITE);
            con_print(io, "Architecture: x86-64", COLOR_CYAN);
            con_putchar(io, 10, COLOR_WHITE);
        } else if (strcmp(cmd, "clear") == 0) {
            con_clear(io);
        } else if (strcmp(cmd, "exit") == 0) {
            con_print(io, "Shutting down...", COLOR_LIGHTRED);
            con_putchar(io, 10, COLOR_WHITE);
            while (1) {}
        } else {
            con_print(io, "Unknown command: ", COLOR_LIGHTRED);
            con_print(io, cmd, COLOR_WHITE);
            con_putchar(io, 10, COLOR_LIGHTRED);
            con_print(io, "Type 'help' for commands", COLOR_LIGHTBLUE);
            con_putchar(io, 10, COLOR_WHITE);
        }
    }
}
