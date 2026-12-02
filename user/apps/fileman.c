#include <stdio.h>
#include <string.h>

void show_help() {
    printf("FILE-MANAGER v1.0\n");
    printf("Commands:\n");
    printf("  ls - List files\n");
    printf("  cd <dir> - Change directory\n");
    printf("  cat <file> - Show file contents\n");
    printf("  rm <file> - Remove file\n");
    printf("  mkdir <dir> - Create directory\n");
    printf("  help - Show this help\n");
}

int main() {
    char cmd[256];
    printf("================================\n");
    printf("  CIT211 FILE-MANAGER v1.0\n");
    printf("================================\n");
    show_help();
    
    while(1) {
        printf("FM> ");
        scanf("%s", cmd);
        
        if (strcmp(cmd, "ls") == 0) {
            printf("  . [DIR]\n");
            printf("  .. [DIR]\n");
            printf("  apps [DIR]\n");
            printf("  calculator\n");
            printf("  textedit\n");
            printf("  fileman\n");
            printf("  clock\n");
            printf("  notepad\n");
            printf("  make\n");
            printf("  var\n");
        } else if (strcmp(cmd, "help") == 0) {
            show_help();
        } else {
            printf("Unknown command: %s\n", cmd);
        }
    }
    
    return 0;
}
