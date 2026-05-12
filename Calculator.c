// C Program to make a Simple Calculator using 
// switch-case statements
#include <stdio.h>
#include <stdbool.h>
#include <math.h>

// ANSI Color Codes
#define COLOR_RED     "\x1b[31m"
#define COLOR_GREEN   "\x1b[32m"
#define COLOR_YELLOW  "\x1b[33m"
#define COLOR_CYAN    "\x1b[36m"
#define COLOR_RESET   "\x1b[0m"

// Helper function to log operations to a file
void save_history(const char* record) {
    // "a" mode opens the file for appending (creates it if it doesn't exist)
    FILE* file = fopen("history.txt", "a");
    if (file) {
        fprintf(file, "%s\n", record);
        fclose(file);
    }
}

void print_help() {
    printf(COLOR_CYAN "\n=== Help Menu ===\n");
    printf(" + : Addition\n");
    printf(" - : Subtraction\n");
    printf(" * : Multiplication\n");
    printf(" / : Division\n");
    printf(" ^ : Power (a^b)\n");
    printf(" r : Square Root (sqrt(a))\n");
    printf(" f : Read from File\n");
    printf(" H : Help\n");
    printf(" q : Quit\n");
    printf("=================\n" COLOR_RESET);
}

void clear_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

bool calculate(char op, double a, double b, double* res) {
    switch (op) {
    case '+':
        *res = a + b;
        return true;
    case '-':
        *res = a - b;
        return true;
    case '*':
        *res = a * b;
        return true;
    case '/':
        if (b == 0.0) {
            fprintf(stderr, COLOR_RED "Error! Division by zero.\n" COLOR_RESET);
            return false;
        }
        *res = a / b;
        return true;
    case '^':
        *res = pow(a, b);
        return true;
    case 'r':
    case 'R':
        if (a < 0) {
            fprintf(stderr, COLOR_RED "Error! Square root of a negative number.\n" COLOR_RESET);
            return false;
        }
        *res = sqrt(a);
        return true;
    default:
        fprintf(stderr, COLOR_RED "Error! Incorrect Operator Value.\n" COLOR_RESET);
        return false;
    }
}

void process_file(const char* filename) {
    FILE* file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, COLOR_RED "Error: Could not open file '%s'.\n" COLOR_RESET, filename);
        return;
    }

    printf(COLOR_YELLOW "\n--- Processing file: %s ---\n" COLOR_RESET, filename);
    char line[256];
    int line_num = 1;

    // Safely read line by line using fgets
    while (fgets(line, sizeof(line), file)) {
        char op;
        double a, b, res;
        char log_buffer[256];

        // Try to read just the operator first to know what to do
        if (sscanf(line, " %c", &op) != 1) {
            line_num++;
            continue; // Skip empty lines
        }

        if (op == 'r' || op == 'R') {
            // Parse operator and one operand
            if (sscanf(line, " %c %lf", &op, &a) != 2) {
                fprintf(stderr, COLOR_RED "Line %d: Error reading operand for '%c'.\n" COLOR_RESET, line_num, op);
            } else if (calculate(op, a, 0, &res)) {
                printf(COLOR_GREEN "Line %d: sqrt(%.2lf) = %.2lf\n" COLOR_RESET, line_num, a, res);
                snprintf(log_buffer, sizeof(log_buffer), "sqrt(%.2lf) = %.2lf", a, res);
                save_history(log_buffer);
            }
        } else if (op == '+' || op == '-' || op == '*' || op == '/' || op == '^') {
            // Parse operator and two operands
            if (sscanf(line, " %c %lf %lf", &op, &a, &b) != 3) {
                fprintf(stderr, COLOR_RED "Line %d: Error reading operands for '%c'.\n" COLOR_RESET, line_num, op);
            } else if (calculate(op, a, b, &res)) {
                printf(COLOR_GREEN "Line %d: %.2lf %c %.2lf = %.2lf\n" COLOR_RESET, line_num, a, op, b, res);
                snprintf(log_buffer, sizeof(log_buffer), "%.2lf %c %.2lf = %.2lf", a, op, b, res);
                save_history(log_buffer);
            }
        } else {
            fprintf(stderr, COLOR_RED "Line %d: Unknown operator '%c'. Skipping line.\n" COLOR_RESET, line_num, op);
        }
        line_num++;
    }

    fclose(file);
    printf(COLOR_YELLOW "--- End of file ---\n" COLOR_RESET);
}

int main(int argc, char* argv[]) {
    char op;
    double a, b, res;
    char log_buffer[256];

    // Support Command Line Arguments (CLI)
    if (argc >= 2) {
        process_file(argv[1]);
    }

    while (true) {
        // Read the operator
        printf("\nEnter an operator (+, -, *, /, ^, r, f for file, H for help, q to quit): ");
        fflush(stdout);
        if (scanf(" %c", &op) != 1) {
            printf(COLOR_YELLOW "\nExiting calculator (End of input detected)...\n" COLOR_RESET);
            break;
        }

        if (op == 'q' || op == 'Q') {
            printf(COLOR_YELLOW "Exiting calculator...\n" COLOR_RESET);
            break;
        }

        if (op == 'H' || op == 'h') {
            print_help();
            continue;
        }

        if (op == 'f' || op == 'F') {
            char filename[256];
            printf("Enter the filename (e.g., contas.txt): ");
            fflush(stdout);
            if (scanf("%255s", filename) != 1) {
                printf(COLOR_YELLOW "\nExiting calculator (End of input detected)...\n" COLOR_RESET);
                break;
            }
            process_file(filename);
            continue;
        }

        // Square root requires only one operand
        if (op == 'r' || op == 'R') {
            printf("Enter one operand: ");
            fflush(stdout);
            if (scanf("%lf", &a) != 1) {
                fprintf(stderr, COLOR_RED "Error! Invalid operand input.\n" COLOR_RESET);
                clear_buffer(); // Clear input buffer safely
                continue;
            }
            
            if (calculate(op, a, 0, &res)) {
                printf(COLOR_GREEN "Result: %.2lf\n" COLOR_RESET, res);
                snprintf(log_buffer, sizeof(log_buffer), "sqrt(%.2lf) = %.2lf", a, res);
                save_history(log_buffer);
            }
        } else if (op == '+' || op == '-' || op == '*' || op == '/' || op == '^') {
            // Read two numbers for all other operations
            printf("Enter two operands: ");
            fflush(stdout);
            if (scanf("%lf %lf", &a, &b) != 2) {
                fprintf(stderr, COLOR_RED "Error! Invalid operand input.\n" COLOR_RESET);
                clear_buffer(); // Clear input buffer safely
                continue;
            }
            
            if (calculate(op, a, b, &res)) {
                printf(COLOR_GREEN "Result: %.2lf\n" COLOR_RESET, res);
                snprintf(log_buffer, sizeof(log_buffer), "%.2lf %c %.2lf = %.2lf", a, op, b, res);
                save_history(log_buffer);
            }
        } else {
            fprintf(stderr, COLOR_RED "Error! Unknown operator '%c'.\n" COLOR_RESET, op);
        }
    }

    return 0;
}