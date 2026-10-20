#include "sched.h"

#include <errno.h>
#include <stdlib.h>
#include <string.h>

static const char *const names[NROOMS] = {
    "Aurora", "Borealis", "Cascade", "Delta", "Everest", "Fjord",
};

const char *room_name(int room)
{
    return room >= 0 && room < NROOMS ? names[room] : "?";
}

void sched_init(struct day *d)
{
    memset(d, 0, sizeof *d);
}

int sched_book(struct day *d, int room, int slot, const char *who)
{
    if (d->who[room][slot][0] != '\0')
        return -1;
    snprintf(d->who[room][slot], WHO_LEN, "%s", who);
    return 0;
}

static int parse_index(const char *s, int limit, int *out)
{
    char *end;
    long v;

    errno = 0;
    v = strtol(s, &end, 10);
    if (errno != 0 || end == s || *end != '\0' || v < 0 || v >= limit)
        return 0;
    *out = (int)v;
    return 1;
}

static void cmd_show(const struct day *d, int room, FILE *out)
{
    int n = 0;

    for (int s = 0; s < NSLOTS; s++)
        if (d->who[room][s][0] != '\0') {
            fprintf(out, "OK %d %s: slot %d %s\n", room, room_name(room), s, d->who[room][s]);
            n++;
        }
    if (n == 0)
        fprintf(out, "OK %d %s: empty\n", room, room_name(room));
}

static void cmd_free(const struct day *d, int room, FILE *out)
{
    fprintf(out, "OK %d %s:", room, room_name(room));
    for (int s = 0; s < NSLOTS; s++)
        if (d->who[room][s][0] == '\0')
            fprintf(out, " %d", s);
    fputc('\n', out);
}

/* One line of the calendar export: <room>,<slot>,<who> */
static void cmd_import(struct day *d, char *arg, FILE *out)
{
    char *room_s = strtok(arg, ",");
    char *slot_s = strtok(NULL, ",");
    char *who = strtok(NULL, ",");
    int room, slot;

    if (room_s == NULL || slot_s == NULL || who == NULL || *who == '\0') {
        fputs("ERR usage: IMPORT <room>,<slot>,<who>\n", out);
        return;
    }
    if (!parse_index(room_s, NROOMS, &room)) {
        fputs("ERR no such room\n", out);
        return;
    }
    slot = atoi(slot_s);
    if (sched_book(d, room, slot, who) != 0)
        fputs("ERR slot taken\n", out);
    else
        fprintf(out, "OK imported %d %d\n", room, slot);
}

int sched_command(struct day *d, const char *line, FILE *out)
{
    char verb[16], a[MAX_LINE], b[MAX_LINE], who[MAX_LINE];
    int room, slot, n;

    a[0] = b[0] = who[0] = '\0';
    n = sscanf(line, "%15s %255s %255s %255s", verb, a, b, who);
    if (n < 1)
        return 1;
    if (strcmp(verb, "QUIT") == 0) {
        fputs("OK bye\n", out);
        return 0;
    }
    if (strcmp(verb, "ROOMS") == 0) {
        for (int r = 0; r < NROOMS; r++)
            fprintf(out, "OK %d %s\n", r, names[r]);
    } else if (strcmp(verb, "BOOK") == 0 && n == 4) {
        if (!parse_index(a, NROOMS, &room) || !parse_index(b, NSLOTS, &slot))
            fputs("ERR room 0-5, slot 0-11\n", out);
        else if (strlen(who) >= WHO_LEN)
            fputs("ERR name too long\n", out);
        else if (sched_book(d, room, slot, who) != 0)
            fputs("ERR slot taken\n", out);
        else
            fprintf(out, "OK room %d slot %d\n", room, slot);
    } else if (strcmp(verb, "CANCEL") == 0 && n == 3) {
        if (!parse_index(a, NROOMS, &room) || !parse_index(b, NSLOTS, &slot))
            fputs("ERR room 0-5, slot 0-11\n", out);
        else {
            d->who[room][slot][0] = '\0';
            fputs("OK\n", out);
        }
    } else if (strcmp(verb, "SHOW") == 0 && n == 2) {
        if (!parse_index(a, NROOMS, &room))
            fputs("ERR no such room\n", out);
        else
            cmd_show(d, room, out);
    } else if (strcmp(verb, "FREE") == 0 && n == 2) {
        if (!parse_index(a, NROOMS, &room))
            fputs("ERR no such room\n", out);
        else
            cmd_free(d, room, out);
    } else if (strcmp(verb, "IMPORT") == 0 && n == 2) {
        cmd_import(d, a, out);
    } else
        fputs("ERR unknown command\n", out);
    return 1;
}
