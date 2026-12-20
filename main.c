/*
 * c-program-haha -- a tiny C console toy that runs on Windows.
 *
 * Build:
 *   gcc -Wall -Wextra -O2 main.c -o app.exe
 *   cl /W4 /Fe:app.exe main.c
 *
 * Standard library only (stdio, stdlib, string, ctype, time).
 * Output is ASCII-only so the Windows console never mangles it.
 */

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

/* ---------- input helpers ---------- */

static void strip_newline(char *s) {
    size_t len = strlen(s);
    while (len > 0 && (s[len - 1] == '\n' || s[len - 1] == '\r')) {
        s[len - 1] = '\0';
        len--;
    }
}

/* Reads one line into buf (newline stripped). Returns 0 on EOF.
 * If the line was longer than the buffer, the rest is flushed so it
 * does not leak into the next prompt. */
static int read_line(char *buf, size_t size) {
    size_t len;
    if (fgets(buf, (int)size, stdin) == NULL) return 0;
    len = strlen(buf);
    if (len > 0 && buf[len - 1] != '\n') {
        int c;
        while ((c = getchar()) != '\n' && c != EOF) { }
    }
    strip_newline(buf);
    return 1;
}

/* Parses the whole line as a long. Returns 1 on success, 0 on garbage. */
static int parse_long(const char *s, long *out) {
    char *end;
    long v;
    while (isspace((unsigned char)*s)) s++;
    if (*s == '\0') return 0;
    v = strtol(s, &end, 10);
    if (end == s) return 0;
    while (isspace((unsigned char)*end)) end++;
    if (*end != '\0') return 0;
    *out = v;
    return 1;
}

/* Parses the whole line as a double. Returns 1 on success, 0 on garbage. */
static int parse_double(const char *s, double *out) {
    char *end;
    double v;
    while (isspace((unsigned char)*s)) s++;
    if (*s == '\0') return 0;
    v = strtod(s, &end);
    if (end == s) return 0;
    while (isspace((unsigned char)*end)) end++;
    if (*end != '\0') return 0;
    *out = v;
    return 1;
}

/* Inclusive random int in [lo, hi]. */
static int rand_range(int lo, int hi) {
    if (hi <= lo) return lo;
    return lo + (int)((double)rand() / ((double)RAND_MAX + 1.0) * (double)(hi - lo + 1));
}

/* ---------- temperature ---------- */

static void convert_temperature(int to_fahrenheit) {
    char line[128];
    double v;

    printf("Enter the temperature: ");
    if (!read_line(line, sizeof(line))) return;
    if (!parse_double(line, &v)) {
        printf("That's not a number, sorry.\n");
        return;
    }
    if (to_fahrenheit) {
        printf("%.1f C = %.1f F\n", v, v * 9.0 / 5.0 + 32.0);
    } else {
        printf("%.1f F = %.1f C\n", v, (v - 32.0) * 5.0 / 9.0);
    }
}

/* ---------- dice roller ---------- */

static void roll_dice(void) {
    char line[128];
    long count = 1;
    long sides = 6;
    long i;
    int total = 0;

    printf("\n-- Dice roller (Enter keeps the default) --\n");

    printf("How many dice? [1]: ");
    if (!read_line(line, sizeof(line))) return;
    if (line[0] != '\0' && !parse_long(line, &count)) {
        printf("Numbers only, please.\n");
        return;
    }
    if (count < 1 || count > 100) {
        printf("Pick between 1 and 100 dice.\n");
        return;
    }

    printf("How many sides? [6]: ");
    if (!read_line(line, sizeof(line))) return;
    if (line[0] != '\0' && !parse_long(line, &sides)) {
        printf("Numbers only, please.\n");
        return;
    }
    if (sides < 2 || sides > 1000) {
        printf("Sides must be between 2 and 1000.\n");
        return;
    }

    printf("Rolling %ldd%ld: ", count, sides);
    for (i = 0; i < count; i++) {
        int r = rand_range(1, (int)sides);
        total += r;
        printf("%d%s", r, (i + 1 < count) ? " " : "");
    }
    printf("\nTotal: %d\n", total);
}

/* ---------- guess the number ---------- */

static void play_guess(int *best) {
    char line[128];
    int secret = rand_range(1, 100);
    int tries = 0;

    printf("\n-- Guess the number --\nI picked one between 1 and 100.\n");

    for (;;) {
        long g;
        printf("Your guess: ");
        if (!read_line(line, sizeof(line))) return;
        if (!parse_long(line, &g)) {
            printf("Numbers only, bestie.\n");
            continue;
        }
        if (g < 1 || g > 100) {
            printf("Stay between 1 and 100.\n");
            continue;
        }
        tries++;
        if (g == secret) {
            printf("Yes! %d was it. You needed %d guess%s.\n",
                   secret, tries, (tries == 1) ? "" : "es");
            if (*best == 0 || tries < *best) {
                *best = tries;
                printf("That's your best score this session. :)\n");
            } else {
                printf("Session best is still %d.\n", *best);
            }
            return;
        }
        printf("%s\n", (g < secret) ? "Higher!" : "Lower!");
    }
}

/* ---------- coin flip ---------- */

static void flip_coin(void) {
    printf("\n-- Coin flip --\n");
    printf("%s\n", rand_range(0, 1) ? "Heads!" : "Tails!");
}

/* ---------- unit converter ---------- */

static void convert_units(void) {
    char line[128];
    long choice = 0;
    double v;

    printf("\n-- Unit converter --\n");
    printf("  1) km -> miles\n");
    printf("  2) miles -> km\n");
    printf("  3) kg -> pounds\n");
    printf("  4) pounds -> kg\n");
    printf("  5) cm -> inches\n");
    printf("  6) inches -> cm\n");
    printf("Pick a conversion: ");
    if (!read_line(line, sizeof(line))) return;
    if (!parse_long(line, &choice) || choice < 1 || choice > 6) {
        printf("Pick a number from 1 to 6.\n");
        return;
    }

    printf("Value: ");
    if (!read_line(line, sizeof(line))) return;
    if (!parse_double(line, &v)) {
        printf("That's not a number, sorry.\n");
        return;
    }

    switch (choice) {
        case 1: printf("%.3f km = %.3f miles\n", v, v * 0.621371); break;
        case 2: printf("%.3f miles = %.3f km\n", v, v * 1.609344); break;
        case 3: printf("%.3f kg = %.3f pounds\n", v, v * 2.204623); break;
        case 4: printf("%.3f pounds = %.3f kg\n", v, v * 0.453592); break;
        case 5: printf("%.3f cm = %.3f inches\n", v, v * 0.393701); break;
        case 6: printf("%.3f inches = %.3f cm\n", v, v * 2.54); break;
        default: break;
    }
}

/* ---------- password generator ---------- */

static void make_password(void) {
    const char lower[] = "abcdefghijkmnopqrstuvwxyz";
    const char upper[] = "ABCDEFGHJKLMNPQRSTUVWXYZ";
    const char digits[] = "23456789";
    const char symbols[] = "!@#$%^&*-_=+?";
    char pool[128];
    char pw[65];
    char line[128];
    long len = 16;
    int i;
    int pool_len;

    printf("\n-- Password generator --\n");
    printf("Length (8-64) [16]: ");
    if (!read_line(line, sizeof(line))) return;
    if (line[0] != '\0' && !parse_long(line, &len)) {
        printf("Numbers only, please.\n");
        return;
    }
    if (len < 8 || len > 64) {
        printf("Length has to be between 8 and 64.\n");
        return;
    }

    snprintf(pool, sizeof(pool), "%s%s%s%s", lower, upper, digits, symbols);
    pool_len = (int)strlen(pool);

    /* One character from every set so all classes show up. */
    pw[0] = lower[rand_range(0, (int)strlen(lower) - 1)];
    pw[1] = upper[rand_range(0, (int)strlen(upper) - 1)];
    pw[2] = digits[rand_range(0, (int)strlen(digits) - 1)];
    pw[3] = symbols[rand_range(0, (int)strlen(symbols) - 1)];

    for (i = 4; i < (int)len; i++) {
        pw[i] = pool[rand_range(0, pool_len - 1)];
    }

    /* Fisher-Yates shuffle so the forced characters are not always first. */
    for (i = (int)len - 1; i > 0; i--) {
        int j = rand_range(0, i);
        char tmp = pw[i];
        pw[i] = pw[j];
        pw[j] = tmp;
    }
    pw[len] = '\0';

    printf("Your password: %s\n", pw);
    printf("(Uses rand(), so it's for fun -- not for your bank.)\n");
}

/* ---------- main ---------- */

int main(void) {
    char name[64];
    char line[128];
    long choice = 0;
    int best_guess = 0; /* best guess-game score this session, 0 = none yet */

    srand((unsigned int)time(NULL));

    printf("========================================\n");
    printf("  Hello from Windows! (c-program-haha)\n");
    printf("========================================\n\n");

    printf("What's your name? ");
    if (!read_line(name, sizeof(name))) return 0;
    if (name[0] == '\0') snprintf(name, sizeof(name), "%s", "friend");
    printf("Hey %s! Welcome in. :)\n\n", name);

    for (;;) {
        printf("Pick something:\n");
        printf("  1) Celsius -> Fahrenheit\n");
        printf("  2) Fahrenheit -> Celsius\n");
        printf("  3) Dice roller\n");
        printf("  4) Guess the number (1-100)\n");
        printf("  5) Coin flip\n");
        printf("  6) Unit converter\n");
        printf("  7) Password generator\n");
        printf("  8) Exit\n");
        printf("> ");

        if (!read_line(line, sizeof(line))) break;
        if (line[0] == '\0') continue;
        if (!parse_long(line, &choice)) {
            printf("Numbers only, bestie. Try 1-8.\n\n");
            continue;
        }

        switch (choice) {
            case 1: convert_temperature(1); break;
            case 2: convert_temperature(0); break;
            case 3: roll_dice(); break;
            case 4: play_guess(&best_guess); break;
            case 5: flip_coin(); break;
            case 6: convert_units(); break;
            case 7: make_password(); break;
            case 8:
                printf("\nBye %s! Have a great day. :)\n", name);
                return 0;
            default:
                printf("Hmm, that's not on the menu. Try 1-8.\n");
                break;
        }
        printf("\n");
    }

    return 0;
}
