#include <stdio.h>
#include <stdlib.h>

// Minimal printf(1): handles backslash escapes and %s / %d substitutions.

int main(int argc, char *argv[]) {
    if (argc < 2)
        return 0;

    const char *fmt = argv[1];
    int arg = 2;
    for (; *fmt; fmt++) {
        if (*fmt == '\\' && fmt[1]) {
            fmt++;
            switch (*fmt) {
                case 'n': putchar('\n'); break;
                case 't': putchar('\t'); break;
                case 'r': putchar('\r'); break;
                case '\\': putchar('\\'); break;
                case 'a': putchar('\a'); break;
                case 'b': putchar('\b'); break;
                default:
                    putchar('\\');
                    putchar(*fmt);
                    break;
            }
        } else if (*fmt == '%' && fmt[1]) {
            fmt++;
            if (*fmt == '%') {
                putchar('%');
            } else if (*fmt == 's') {
                if (arg < argc)
                    fputs(argv[arg++], stdout);
            } else if (*fmt == 'd') {
                if (arg < argc)
                    printf("%d", atoi(argv[arg++]));
            } else {
                putchar('%');
                putchar(*fmt);
            }
        } else {
            putchar(*fmt);
        }
    }
    return 0;
}
