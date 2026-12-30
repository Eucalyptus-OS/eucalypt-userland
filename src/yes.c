#include <stdio.h>
#include <string.h>

int main(int argc, char *argv[]) {
    const char *line = (argc > 1) ? argv[1] : "y";
    size_t len = strlen(line);
    for (;;) {
        if (fwrite(line, 1, len, stdout) != len || putchar('\n') == EOF)
            return 1;
    }
}
