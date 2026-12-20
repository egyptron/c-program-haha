#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

static void strip_newline(char *s) {
    size_t len = strlen(s);
    while (len > 0 && (s[len - 1] == '\n' || s[len - 1] == '\r')) {
        s[len - 1] = '\0';
        len--;
    }
}

static double c_to_f(double c) { return c * 9.0 / 5.0 + 32.0; }
static double f_to_c(double f) { return (f - 32.0) * 5.0 / 9.0; }

int main(void) {
    char name[64];
    char line[128];
    int choice = 0;

    srand((unsigned int)time(NULL));

    printf("========================================\n");
    printf("  Hello from Windows! (c-program-haha)\n");
    printf("========================================\n\n");

    printf("What's your name? ");
    if (fgets(name, sizeof(name), stdin) == NULL) return 0;
    strip_newline(name);
    if (name[0] == '\0') strcpy(name, "friend");
    printf("Hey %s! Welcome in. :)\n\n", name);

    for (;;) {
        printf("Pick something:\n");
        printf("  1) Celsius -> Fahrenheit\n");
        printf("  2) Fahrenheit -> Celsius\n");
        printf("  3) Roll a die\n");
        printf("  4) Exit\n");
        printf("> ");

        if (fgets(line, sizeof(line), stdin) == NULL) break;
        choice = atoi(line);

        if (choice == 4) {
            printf("\nBye %s! Have a great day. :)\n", name);
            break;
        } else if (choice == 1 || choice == 2) {
            double value;
            printf("Enter the temperature: ");
            if (fgets(line, sizeof(line), stdin) == NULL) break;
            value = atof(line);
            if (choice == 1)
                printf("%.1f C = %.1f F\n\n", value, c_to_f(value));
            else
                printf("%.1f F = %.1f C\n\n", value, f_to_c(value));
        } else if (choice == 3) {
            printf("You rolled a %d!\n\n", (rand() % 6) + 1);
        } else {
            printf("Hmm, that's not on the menu. Try 1-4.\n\n");
        }
    }
    return 0;
}
