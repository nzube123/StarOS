#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int main() {
    printf("================================\n");
    printf("  CIT211 MAKE - Script Maker v1.0\n");
    printf("================================\n");
    printf("Commands:\n");
    printf("  :w script.sh - Write shell script\n");
    printf("  :r script.sh - Run script\n");
    printf("  :l - List scripts\n");
    printf("  :q - Quit\n");
    
    char cmd[256];
    char script[4096] = {"#!/bin/sh\n"};
    int len = 14;
    
    while(1) {
        printf("MAKE> ");
        scanf("%s", cmd);
        
        if (strcmp(cmd, ":w") == 0) {
            char name[256];
            scanf("%s", name);
            FILE *f = fopen(name, "w");
            if (f) {
                fprintf(f, "%s", script);
                fclose(f);
                printf("Script saved: %s\n", name);
            }
        }
        else if (strcmp(cmd, ":r") == 0) {
            char name[256];
            scanf("%s", name);
            system(name);
        }
        else if (strcmp(cmd, ":l") == 0) {
            printf("Scripts: script.sh\n");
        }
        else if (strcmp(cmd, ":q") == 0) {
            break;
        }
        else {
            printf("  >> ");
            fgets(cmd, sizeof(cmd), stdin);
            if (len + strlen(cmd) < sizeof(script) - 1) {
                strcat(script + len, cmd);
                len += strlen(cmd);
            }
        }
    }
    
    return 0;
}
