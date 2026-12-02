#include <stdio.h>
#include <string.h>

#define MAX_NOTES 1024
#define MAX_NOTE_SIZE 4096

char notes[MAX_NOTES][MAX_NOTE_SIZE];
int note_count = 0;

void show_help() {
    printf("NOTEPAD v1.0\n");
    printf("  :n - New note\n");
    printf("  :l - List all notes\n");
    printf("  :e - Edit current note\n");
    printf("  :s <name> - Save note with name\n");
    printf("  :v <name> - View note\n");
    printf("  :q - Quit\n");
}

int main() {
    char cmd[32];
    printf("================================\n");
    printf("  CIT211 NOTEPAD v1.0\n");
    printf("================================\n");
    show_help();
    
    while(1) {
        printf("NOTE> ");
        scanf("%s", cmd);
        
        if (strcmp(cmd, ":n") == 0) {
            if (note_count < MAX_NOTES) {
                printf("Enter note text (empty to finish):\n");
                char text[4096];
                int len = 0;
                while(1) {
                    char line[256];
                    if (!fgets(line, sizeof(line), stdin)) break;
                    if (line[0] == '\n' || line[0] == '\0') break;
                    if (len + strlen(line) < 4096) {
                        strcpy(notes[note_count] + len, line);
                        len += strlen(line);
                    }
                }
                notes[note_count][len] = 0;
                note_count++;
                printf("Note created!\n");
            } else {
                printf("Too many notes!\n");
            }
        }
        else if (strcmp(cmd, ":l") == 0) {
            printf("Your notes:\n");
            for (int i = 0; i < note_count; i++) {
                printf("  [%d] %.*s\n", i + 1, 40, notes[i]);
            }
        }
        else if (strcmp(cmd, ":q") == 0) {
            printf("Goodbye from Notepad!\n");
            break;
        }
        else if (strcmp(cmd, ":h") == 0) {
            show_help();
        }
    }
    
    return 0;
}
