#ifndef ROOMSCHED_SCHED_H
#define ROOMSCHED_SCHED_H

#include <stdio.h>

#define NROOMS 6
#define NSLOTS 12
#define WHO_LEN 24
#define MAX_LINE 256

struct day {
    char who[NROOMS][NSLOTS][WHO_LEN];
};

void sched_init(struct day *d);
/* Books one slot. The caller has already checked room and slot.
 * Returns 0, or -1 if the slot is taken. */
int sched_book(struct day *d, int room, int slot, const char *who);
const char *room_name(int room);
/* Executes one command line; returns 0 when the session should end. */
int sched_command(struct day *d, const char *line, FILE *out);

#endif
