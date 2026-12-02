#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_VARS 256
#define VAR_NAME_LEN 64
#define VAR_VAL_LEN 256

char var_names[MAX_VARS][VAR_NAME_LEN];
char var_values[MAX_VARS][VAR_VAL_LEN];
int var_count = 0;

void show_help() {
    printf("VARIABLE MANAGER v1.0\n");
    printf("  set <name> <value> - Set variable\n");
    printf("  get <name> - Get variable value\n");
    printf("  list - List all variables\n");
    printf("  unset <name> - Delete variable\n");
    printf("  export - Export all variables\n");
}

int main() {
    char cmd[128];
    printf("================================\n");
    printf("  CIT211 VAR v1.0\n");
    printf("================================\n");
    show_help();
    
    while(1) {
        printf("VAR> ");
        scanf("%s", cmd);
        
        if (strcmp(cmd, "set") == 0) {
            char name[VAR_NAME_LEN], value[VAR_VAL_LEN];
            scanf("%s %s", name, value);
            if (var_count < MAX_VARS) {
                strcpy(var_names[var_count], name);
                strcpy(var_values[var_count], value);
                var_count++;
                printf("Variable set: %s = %s\n", name, value);
            } else {
                printf("Too many variables!\n");
            }
        }
        else if (strcmp(cmd, "get") == 0) {
            char name[VAR_NAME_LEN];
            scanf("%s", name);
            for (int i = 0; i < var_count; i++) {
                if (strcmp(var_names[i], name) == 0) {
                    printf("%s=%s\n", name, var_values[i]);
                }
            }
        }
        else if (strcmp(cmd, "list") == 0) {
            printf("Variables:\n");
            for (int i = 0; i < var_count; i++) {
                printf("  %s=%s\n", var_names[i], var_values[i]);
            }
        }
        else if (strcmp(cmd, "unset") == 0) {
            char name[VAR_NAME_LEN];
            scanf("%s", name);
            for (int i = 0; i < var_count; i++) {
                if (strcmp(var_names[i], name) == 0) {
                    for (int j = i; j < var_count - 1; j++) {
                        strcpy(var_names[j], var_names[j + 1]);
                        strcpy(var_values[j], var_values[j + 1]);
                    }
                    var_count--;
                    printf("Variable removed: %s\n", name);
                }
            }
        }
        else if (strcmp(cmd, "export") == 0) {
            for (int i = 0; i < var_count; i++) {
                printf("export %s=%s\n", var_names[i], var_values[i]);
            }
        }
        else if (strcmp(cmd, ":q") == 0) {
            break;
        }
    }
    
    return 0;
}
