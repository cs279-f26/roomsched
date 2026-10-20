#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "sched.h"

int main(void)
{
    struct day *d = malloc(sizeof *d);
    char line[MAX_LINE];

    if (d == NULL)
        return 1;
    sched_init(d);
    setvbuf(stdout, NULL, _IOLBF, 0);
    puts("roomsched ready");
    while (fgets(line, sizeof line, stdin) != NULL) {
        line[strcspn(line, "\r\n")] = '\0';
        if (!sched_command(d, line, stdout))
            break;
    }
    free(d);
    return 0;
}
