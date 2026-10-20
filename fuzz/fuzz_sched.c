/* libFuzzer harness: the input is a sequence of command lines. */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "sched.h"

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
    struct day *d = malloc(sizeof *d);
    FILE *sink = fopen("/dev/null", "w");
    char *text = malloc(size + 1), *line, *save = NULL;

    memcpy(text, data, size);
    text[size] = '\0';
    sched_init(d);
    for (line = strtok_r(text, "\n", &save); line != NULL; line = strtok_r(NULL, "\n", &save))
        if (strlen(line) < MAX_LINE)
            sched_command(d, line, sink);
    free(text);
    fclose(sink);
    free(d);
    return 0;
}
