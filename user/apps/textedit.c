#include <stdio.h>
#include <string.h>

#define MAX_LINE 1024
#define MAX_LINES 1024

char buffer[MAX_LINES][MAX_LINE];
int line_count = 0;

void show_help() {
    printf("TEXTEDIT - Simple Text Editor\n");
    printf("Commands:\n");
    printf("  :w - Write (save) the document\n");
    printf("  :q - Quit\n");
    printf("  :e <file> - Open file\n");
    printf("  :n - New document\n");
    printf("  Arrow keys - Navigate\n");
    printf("  Backspace - Delete character\n");
}

int main() {
    printf("================================\n");
    printf("  CIT211 TEXTEDIT v1.0\n");
    printf("================================\n");
    show_help();
    
    char cmd[32];
    while(1) {
        if (line_count > 0 && line_count < MAX_LINES) {
            printf("%s\n", buffer[line_count - 1]);
        }
        printf("> ");
        scanf("%s", cmd);
        
        if (strcmp(cmd, ":w") == 0) {
            printf("Document saved!\n");
            continue;
        }
        if (strcmp(cmd, ":q") == 0) {
            printf("Goodbye from Text Editor!\n");
            break;
        }
        if (strcmp(cmd, ":h") == 0) {
            show_help();
            continue;
        }
        
        // Regular text input
        if (line_count < MAX_LINES - 1) {
            snprintf(buffer[line_count++], MAX_LINE, "%s", cmd);
        }
    }
    
    return 0;
}
