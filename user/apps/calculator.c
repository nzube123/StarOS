#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    printf("================================\n");
    printf("  CIT211 CALCULATOR v1.0\n");
    printf("================================\n");
    
    double a, b;
    char op;
    
    printf("Enter expression (e.g., 5 + 3): ");
    if (scanf("%lf %c %lf", &a, &op, &b) != 3) {
        printf("Error: Invalid expression!\n");
        return 1;
    }
    
    switch(op) {
        case '+': printf("%.2lf + %.2lf = %.2lf\n", a, b, a + b); break;
        case '-': printf("%.2lf - %.2lf = %.2lf\n", a, b, a - b); break;
        case '*': printf("%.2lf * %.2lf = %.2lf\n", a, b, a * b); break;
        case '/':
            if (b != 0) printf("%.2lf / %.2lf = %.2lf\n", a, b, a / b);
            else printf("Error: Division by zero!\n");
            break;
        default: printf("Unknown operator: %c\n", op); break;
    }
    
    printf("================================\n");
    return 0;
}
