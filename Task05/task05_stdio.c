#include <stdio.h>
#include <string.h>

int main(void) {
    const char *text = "train 12 arrived\nplatform 2 clear\ndoors closed\n"
                       "signal green\nno fault\n";
    FILE *f = fopen("events.log", "w");
    if (!f) return 1;
    fputs(text, f);
    fclose(f);

    f = fopen("events.log", "r");
    if (!f) return 1;
    char line[64];
    long lines = 0, bytes = 0;
    while (fgets(line, sizeof line, f)) {
        size_t len = strlen(line);
        bytes += len;
        if (len && line[len - 1] == '\n') lines++;
    }
    fclose(f);
    remove("events.log");
    printf("lines %ld, bytes %ld\n", lines, bytes);
    return 0;
}
